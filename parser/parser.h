#ifndef PARSER_H
#define PARSER_H

#include "ast.h"
#include "../lexer/token.h"
#include <vector>
#include <memory>

class Parser {
private:
    std::vector<Token> tokens;
    int current = 0;

    bool isAtEnd();
    Token peek();
    Token previous();
    bool check(TokenType type);
    bool match(std::vector<TokenType> types);
    Token advance();
    Token consume(TokenType type, const std::string& message);

    std::shared_ptr<ProgramNode> program();
    std::shared_ptr<AstNode> statement();
    std::shared_ptr<AstNode> functionDefinition();
    std::shared_ptr<AstNode> classDefinition();
    std::shared_ptr<AstNode> assignmentStatement();
    std::shared_ptr<AstNode> ifStatement();
    std::shared_ptr<AstNode> whileStatement();
    std::shared_ptr<AstNode> returnStatement();
    std::shared_ptr<AstNode> printStatement();
    std::shared_ptr<AstNode> expressionStatement();
    std::shared_ptr<ExpressionNode> expression();
    std::shared_ptr<ExpressionNode> assignment();
    std::shared_ptr<ExpressionNode> logicalOr();
    std::shared_ptr<ExpressionNode> logicalAnd();
    std::shared_ptr<ExpressionNode> equality();
    std::shared_ptr<ExpressionNode> comparison();
    std::shared_ptr<ExpressionNode> term();
    std::shared_ptr<ExpressionNode> factor();
    std::shared_ptr<ExpressionNode> unary();
    std::shared_ptr<ExpressionNode> call();
    std::shared_ptr<ExpressionNode> primary();
    std::shared_ptr<ExpressionNode> finishCall(std::shared_ptr<ExpressionNode> callee);

    std::vector<std::shared_ptr<AstNode>> block();

public:
    Parser(const std::vector<Token>& tokens);
    std::shared_ptr<ProgramNode> parse();
};

#endif

