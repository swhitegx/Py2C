#include "semantic_analyzer.h"
#include <iostream>

SemanticAnalyzer::SemanticAnalyzer() {
    currentScope = std::make_shared<SymbolTable>(nullptr);
}

void SemanticAnalyzer::analyze(std::shared_ptr<ProgramNode> ast) {
    analyzeNode(ast);
}

void SemanticAnalyzer::enterScope() {
    currentScope = std::make_shared<SymbolTable>(currentScope);
}

void SemanticAnalyzer::exitScope() {
    if (currentScope->getParent()) {
        currentScope = currentScope->getParent();
    } else {
        errors.push_back("Semantic Error: Attempted to exit global scope.");
    }
}

void SemanticAnalyzer::error(const Token& token, const std::string& message) {
    errors.push_back("Semantic Error at Line " + std::to_string(token.line) + ", Column " + std::to_string(token.column) + ": " + message);
}

void SemanticAnalyzer::analyzeNode(std::shared_ptr<AstNode> node) {
    if (!node) return;

    switch (node->type) {
        case NODE_PROGRAM: analyzeProgram(std::static_pointer_cast<ProgramNode>(node)); break;
        case NODE_ASSIGNMENT_STATEMENT: analyzeAssignmentStatement(std::static_pointer_cast<AssignmentStatementNode>(node)); break;
        case NODE_IF_STATEMENT: analyzeIfStatement(std::static_pointer_cast<IfStatementNode>(node)); break;
        case NODE_WHILE_STATEMENT: analyzeWhileStatement(std::static_pointer_cast<WhileStatementNode>(node)); break;
        case NODE_FUNCTION_DEFINITION: analyzeFunctionDefinition(std::static_pointer_cast<FunctionDefinitionNode>(node)); break;
        case NODE_RETURN_STATEMENT: analyzeReturnStatement(std::static_pointer_cast<ReturnStatementNode>(node)); break;
        case NODE_CLASS_DEFINITION: analyzeClassDefinition(std::static_pointer_cast<ClassDefinitionNode>(node)); break;
        case NODE_PRINT_STATEMENT: analyzePrintStatement(std::static_pointer_cast<PrintStatementNode>(node)); break;
        case NODE_EXPRESSION_STATEMENT: analyzeExpressionStatement(std::static_pointer_cast<ExpressionStatementNode>(node)); break;
        case NODE_BINARY_EXPRESSION: analyzeBinaryExpression(std::static_pointer_cast<BinaryExpressionNode>(node)); break;
        case NODE_UNARY_EXPRESSION: analyzeUnaryExpression(std::static_pointer_cast<UnaryExpressionNode>(node)); break;
        case NODE_CALL_EXPRESSION: analyzeCallExpression(std::static_pointer_cast<CallExpressionNode>(node)); break;
        case NODE_LITERAL: analyzeLiteral(std::static_pointer_cast<LiteralNode>(node)); break;
        case NODE_IDENTIFIER: analyzeIdentifier(std::static_pointer_cast<IdentifierNode>(node)); break;
        case NODE_ASSIGNMENT_EXPRESSION: analyzeAssignmentExpression(std::static_pointer_cast<AssignmentExpressionNode>(node)); break;
        case NODE_DOT_EXPRESSION: analyzeDotExpression(std::static_pointer_cast<DotExpressionNode>(node)); break;
        default: 
            std::cerr << "Unknown AST node type in semantic analyzer: " << node->type << std::endl;
            exit(1);
    }
}

void SemanticAnalyzer::analyzeProgram(std::shared_ptr<ProgramNode> node) {
    for (const auto& stmt : node->statements) {
        analyzeNode(stmt);
    }
}

void SemanticAnalyzer::analyzeAssignmentStatement(std::shared_ptr<AssignmentStatementNode> node) {
    analyzeNode(node->value); // Analyze the value being assigned

    if (node->target->type == NODE_IDENTIFIER) {
        auto identifier = std::static_pointer_cast<IdentifierNode>(node->target);
        if (!currentScope->lookup(identifier->token.lexeme)) {
            currentScope->define(identifier->token.lexeme, SYMBOL_VARIABLE);
        }
    } else if (node->target->type == NODE_DOT_EXPRESSION) {
        analyzeNode(node->target); // Analyze the object and member
    } else {
        error(node->token, "Invalid assignment target.");
    }
}

void SemanticAnalyzer::analyzeIfStatement(std::shared_ptr<IfStatementNode> node) {
    analyzeNode(node->condition);
    // Enter new scope for then branch
    enterScope();
    for (const auto& stmt : node->thenBranch) {
        analyzeNode(stmt);
    }
    exitScope();

    if (!node->elseBranch.empty()) {
        // Enter new scope for else branch
        enterScope();
        for (const auto& stmt : node->elseBranch) {
            analyzeNode(stmt);
        }
        exitScope();
    }
}

void SemanticAnalyzer::analyzeWhileStatement(std::shared_ptr<WhileStatementNode> node) {
    analyzeNode(node->condition);
    // Enter new scope for while body
    enterScope();
    for (const auto& stmt : node->body) {
        analyzeNode(stmt);
    }
    exitScope();
}

void SemanticAnalyzer::analyzeFunctionDefinition(std::shared_ptr<FunctionDefinitionNode> node) {
    // Add function to current symbol table (global or enclosing scope)
    currentScope->define(node->name->token.lexeme, SYMBOL_FUNCTION);

    // Enter new scope for function body
    enterScope();

    // Add parameters to function's symbol table
    for (const auto& param : node->parameters) {
        currentScope->define(param->token.lexeme, SYMBOL_PARAMETER);
    }

    // Analyze function body
    for (const auto& stmt : node->body) {
        analyzeNode(stmt);
    }
    exitScope(); // Exit scope
}

void SemanticAnalyzer::analyzeReturnStatement(std::shared_ptr<ReturnStatementNode> node) {
    if (node->value) {
        analyzeNode(node->value);
    }
}

void SemanticAnalyzer::analyzeClassDefinition(std::shared_ptr<ClassDefinitionNode> node) {
    // Add class to current symbol table
    currentScope->define(node->name->token.lexeme, SYMBOL_CLASS);

    // Enter new scope for class body
    enterScope();

    // Analyze base classes (check if they exist)
    for (const auto& base : node->baseClasses) {
        if (!currentScope->lookup(base->token.lexeme)) {
            error(base->token, "Base class \"" + base->token.lexeme + "\" not found.");
        }
    }

    // Analyze class body
    for (const auto& stmt : node->body) {
        analyzeNode(stmt);
    }
    exitScope(); // Exit scope
}

void SemanticAnalyzer::analyzePrintStatement(std::shared_ptr<PrintStatementNode> node) {
    analyzeNode(node->expression);
}

void SemanticAnalyzer::analyzeExpressionStatement(std::shared_ptr<ExpressionStatementNode> node) {
    analyzeNode(node->expression);
}

void SemanticAnalyzer::analyzeBinaryExpression(std::shared_ptr<BinaryExpressionNode> node) {
    analyzeNode(node->left);
    analyzeNode(node->right);
    // TODO: Implement type checking for binary operations
}

void SemanticAnalyzer::analyzeUnaryExpression(std::shared_ptr<UnaryExpressionNode> node) {
    analyzeNode(node->operand);
    // TODO: Implement type checking for unary operations
}

void SemanticAnalyzer::analyzeCallExpression(std::shared_ptr<CallExpressionNode> node) {
    analyzeNode(node->callee);
    for (const auto& arg : node->arguments) {
        analyzeNode(arg);
    }
    // TODO: Implement function/method call resolution and argument type checking
}

void SemanticAnalyzer::analyzeLiteral(std::shared_ptr<LiteralNode> node) {
    // Literals are self-contained, no further analysis needed for now
}

void SemanticAnalyzer::analyzeIdentifier(std::shared_ptr<IdentifierNode> node) {
    if (!currentScope->lookup(node->token.lexeme)) {
        error(node->token, "Undefined identifier: \"" + node->token.lexeme + "\".");
    }
}

void SemanticAnalyzer::analyzeAssignmentExpression(std::shared_ptr<AssignmentExpressionNode> node) {
    analyzeNode(node->value); // Analyze the value being assigned

    if (node->target->type == NODE_IDENTIFIER) {
        auto identifier = std::static_pointer_cast<IdentifierNode>(node->target);
        if (!currentScope->lookup(identifier->token.lexeme)) {
            error(identifier->token, "Undefined identifier in assignment expression: \"" + identifier->token.lexeme + "\".");
        }
    } else if (node->target->type == NODE_DOT_EXPRESSION) {
        analyzeNode(node->target); // Analyze the object and member
    } else {
        error(node->token, "Invalid assignment target in expression.");
    }
}

void SemanticAnalyzer::analyzeDotExpression(std::shared_ptr<DotExpressionNode> node) {
    analyzeNode(node->object); // Analyze the object part
    // For now, we don't do full member lookup, just ensure the object is analyzed.
    // Full member lookup would require class definitions and their members.
}


