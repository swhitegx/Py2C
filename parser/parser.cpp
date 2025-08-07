#include "parser.h"
#include <iostream>
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

std::shared_ptr<ProgramNode> Parser::parse() {
    return program();
}

bool Parser::isAtEnd() {
    return peek().type == TOKEN_EOF;
}

Token Parser::peek() {
    return tokens[current];
}

Token Parser::previous() {
    return tokens[current - 1];
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;
    return peek().type == type;
}

bool Parser::match(std::vector<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    
    std::cerr << "Parse error: " << message << " at line " << peek().line << std::endl;
    throw std::runtime_error(message);
}

std::shared_ptr<ProgramNode> Parser::program() {
    auto prog = std::make_shared<ProgramNode>();
    
    while (!isAtEnd()) {
        auto stmt = statement();
        if (stmt) {
            prog->statements.push_back(stmt);
        }
    }
    
    return prog;
}

std::shared_ptr<AstNode> Parser::statement() {
    try {
        if (match({TOKEN_DEF})) return functionDefinition();
        if (match({TOKEN_CLASS})) return classDefinition();
        if (match({TOKEN_IF})) return ifStatement();
        if (match({TOKEN_WHILE})) return whileStatement();
        if (match({TOKEN_RETURN})) return returnStatement();
        if (match({TOKEN_PRINT})) return printStatement();
        
        return expressionStatement();
    } catch (const std::exception& e) {
        // Skip to next statement on error
        while (!isAtEnd() && !check(TOKEN_EOF)) {
            advance();
            if (previous().type == TOKEN_EOF) break;
        }
        return nullptr;
    }
}

std::shared_ptr<AstNode> Parser::functionDefinition() {
    auto func = std::make_shared<FunctionDefinitionNode>();
    
    auto name = std::make_shared<IdentifierNode>();
    name->token = consume(TOKEN_IDENTIFIER, "Expected function name");
    func->name = name;
    
    consume(TOKEN_LEFT_PAREN, "Expected '(' after function name");
    
    if (!check(TOKEN_RIGHT_PAREN)) {
        do {
            auto param = std::make_shared<IdentifierNode>();
            param->token = consume(TOKEN_IDENTIFIER, "Expected parameter name");
            func->parameters.push_back(param);
        } while (match({TOKEN_COMMA}));
    }
    
    consume(TOKEN_RIGHT_PAREN, "Expected ')' after parameters");
    consume(TOKEN_COLON, "Expected ':' after function signature");
    
    func->body = block();
    
    return func;
}

std::shared_ptr<AstNode> Parser::classDefinition() {
    auto cls = std::make_shared<ClassDefinitionNode>();
    
    auto name = std::make_shared<IdentifierNode>();
    name->token = consume(TOKEN_IDENTIFIER, "Expected class name");
    cls->name = name;
    
    if (match({TOKEN_LEFT_PAREN})) {
        if (!check(TOKEN_RIGHT_PAREN)) {
            do {
                auto base = std::make_shared<IdentifierNode>();
                base->token = consume(TOKEN_IDENTIFIER, "Expected base class name");
                cls->baseClasses.push_back(base);
            } while (match({TOKEN_COMMA}));
        }
        consume(TOKEN_RIGHT_PAREN, "Expected ')' after base classes");
    }
    
    consume(TOKEN_COLON, "Expected ':' after class signature");
    
    cls->body = block();
    
    return cls;
}

std::shared_ptr<AstNode> Parser::ifStatement() {
    auto ifStmt = std::make_shared<IfStatementNode>();
    
    ifStmt->condition = expression();
    consume(TOKEN_COLON, "Expected ':' after if condition");
    
    ifStmt->thenBranch = block();
    
    if (match({TOKEN_ELSE})) {
        consume(TOKEN_COLON, "Expected ':' after else");
        ifStmt->elseBranch = block();
    }
    
    return ifStmt;
}

std::shared_ptr<AstNode> Parser::whileStatement() {
    auto whileStmt = std::make_shared<WhileStatementNode>();
    
    whileStmt->condition = expression();
    consume(TOKEN_COLON, "Expected ':' after while condition");
    
    whileStmt->body = block();
    
    return whileStmt;
}

std::shared_ptr<AstNode> Parser::returnStatement() {
    auto returnStmt = std::make_shared<ReturnStatementNode>();
    
    if (!check(TOKEN_EOF) && peek().line == previous().line) {
        returnStmt->value = expression();
    }
    
    return returnStmt;
}

std::shared_ptr<AstNode> Parser::printStatement() {
    auto printStmt = std::make_shared<PrintStatementNode>();
    
    consume(TOKEN_LEFT_PAREN, "Expected '(' after print");
    printStmt->expression = expression();
    consume(TOKEN_RIGHT_PAREN, "Expected ')' after print expression");
    
    return printStmt;
}

std::shared_ptr<AstNode> Parser::expressionStatement() {
    auto expr = expression();
    
    // Check if this is an assignment
    if (expr && current < tokens.size() && tokens[current].type == TOKEN_EQUAL) {
        advance(); // consume '='
        auto assignStmt = std::make_shared<AssignmentStatementNode>();
        assignStmt->target = expr;
        assignStmt->value = expression();
        return assignStmt;
    }
    
    auto exprStmt = std::make_shared<ExpressionStatementNode>();
    exprStmt->expression = expr;
    return exprStmt;
}

std::shared_ptr<ExpressionNode> Parser::expression() {
    return assignment();
}

std::shared_ptr<ExpressionNode> Parser::assignment() {
    auto expr = logicalOr();
    
    if (match({TOKEN_EQUAL})) {
        auto value = assignment();
        auto assignExpr = std::make_shared<AssignmentExpressionNode>();
        assignExpr->target = expr;
        assignExpr->value = value;
        return assignExpr;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::logicalOr() {
    auto expr = logicalAnd();
    
    while (match({TOKEN_OR})) {
        Token op = previous();
        auto right = logicalAnd();
        auto binary = std::make_shared<BinaryExpressionNode>();
        binary->left = expr;
        binary->token = op;
        binary->right = right;
        expr = binary;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::logicalAnd() {
    auto expr = equality();
    
    while (match({TOKEN_AND})) {
        Token op = previous();
        auto right = equality();
        auto binary = std::make_shared<BinaryExpressionNode>();
        binary->left = expr;
        binary->token = op;
        binary->right = right;
        expr = binary;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::equality() {
    auto expr = comparison();
    
    while (match({TOKEN_BANG_EQUAL, TOKEN_EQUAL_EQUAL})) {
        Token op = previous();
        auto right = comparison();
        auto binary = std::make_shared<BinaryExpressionNode>();
        binary->left = expr;
        binary->token = op;
        binary->right = right;
        expr = binary;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::comparison() {
    auto expr = term();
    
    while (match({TOKEN_GREATER, TOKEN_GREATER_EQUAL, TOKEN_LESS, TOKEN_LESS_EQUAL})) {
        Token op = previous();
        auto right = term();
        auto binary = std::make_shared<BinaryExpressionNode>();
        binary->left = expr;
        binary->token = op;
        binary->right = right;
        expr = binary;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::term() {
    auto expr = factor();
    
    while (match({TOKEN_MINUS, TOKEN_PLUS})) {
        Token op = previous();
        auto right = factor();
        auto binary = std::make_shared<BinaryExpressionNode>();
        binary->left = expr;
        binary->token = op;
        binary->right = right;
        expr = binary;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::factor() {
    auto expr = unary();
    
    while (match({TOKEN_SLASH, TOKEN_STAR, TOKEN_MODULO})) {
        Token op = previous();
        auto right = unary();
        auto binary = std::make_shared<BinaryExpressionNode>();
        binary->left = expr;
        binary->token = op;
        binary->right = right;
        expr = binary;
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::unary() {
    if (match({TOKEN_BANG, TOKEN_MINUS})) {
        Token op = previous();
        auto right = unary();
        auto unaryExpr = std::make_shared<UnaryExpressionNode>();
        unaryExpr->token = op;
        unaryExpr->operand = right;
        return unaryExpr;
    }
    
    return call();
}

std::shared_ptr<ExpressionNode> Parser::call() {
    auto expr = primary();
    
    while (true) {
        if (match({TOKEN_LEFT_PAREN})) {
            expr = finishCall(expr);
        } else if (match({TOKEN_DOT})) {
            auto name = std::make_shared<IdentifierNode>();
            name->token = consume(TOKEN_IDENTIFIER, "Expected property name after '.'");
            auto dotExpr = std::make_shared<DotExpressionNode>();
            dotExpr->object = expr;
            dotExpr->member = name;
            expr = dotExpr;
        } else {
            break;
        }
    }
    
    return expr;
}

std::shared_ptr<ExpressionNode> Parser::finishCall(std::shared_ptr<ExpressionNode> callee) {
    auto callExpr = std::make_shared<CallExpressionNode>();
    callExpr->callee = callee;
    
    if (!check(TOKEN_RIGHT_PAREN)) {
        do {
            callExpr->arguments.push_back(expression());
        } while (match({TOKEN_COMMA}));
    }
    
    consume(TOKEN_RIGHT_PAREN, "Expected ')' after arguments");
    return callExpr;
}

std::shared_ptr<ExpressionNode> Parser::primary() {
    if (match({TOKEN_TRUE})) {
        auto literal = std::make_shared<LiteralNode>();
        literal->token = previous();
        literal->value = "true";
        return literal;
    }
    
    if (match({TOKEN_FALSE})) {
        auto literal = std::make_shared<LiteralNode>();
        literal->token = previous();
        literal->value = "false";
        return literal;
    }
    
    if (match({TOKEN_NONE})) {
        auto literal = std::make_shared<LiteralNode>();
        literal->token = previous();
        literal->value = "null";
        return literal;
    }
    
    if (match({TOKEN_NUMBER, TOKEN_STRING})) {
        auto literal = std::make_shared<LiteralNode>();
        literal->token = previous();
        literal->value = previous().lexeme;
        return literal;
    }
    
    if (match({TOKEN_IDENTIFIER})) {
        auto identifier = std::make_shared<IdentifierNode>();
        identifier->token = previous();
        return identifier;
    }
    
    if (match({TOKEN_LEFT_PAREN})) {
        auto expr = expression();
        consume(TOKEN_RIGHT_PAREN, "Expected ')' after expression");
        return expr;
    }
    
    std::cerr << "Parse error: Unexpected token " << peek().lexeme << " at line " << peek().line << std::endl;
    throw std::runtime_error("Unexpected token");
}

std::vector<std::shared_ptr<AstNode>> Parser::block() {
    std::vector<std::shared_ptr<AstNode>> statements;
    
    consume(TOKEN_INDENT, "Expected indentation after ':'");
    
    while (!check(TOKEN_DEDENT) && !isAtEnd()) {
        auto stmt = statement();
        if (stmt) {
            statements.push_back(stmt);
        }
    }
    
    consume(TOKEN_DEDENT, "Expected dedent after block");
    
    return statements;
}

