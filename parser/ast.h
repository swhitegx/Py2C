#ifndef AST_H
#define AST_H

#include <memory>
#include <vector>
#include <string>
#include "../lexer/token.h"

enum NodeType {
    NODE_PROGRAM,
    NODE_FUNCTION_DEFINITION,
    NODE_CLASS_DEFINITION,
    NODE_ASSIGNMENT_STATEMENT,
    NODE_IF_STATEMENT,
    NODE_WHILE_STATEMENT,
    NODE_RETURN_STATEMENT,
    NODE_PRINT_STATEMENT,
    NODE_EXPRESSION_STATEMENT,
    NODE_BINARY_EXPRESSION,
    NODE_UNARY_EXPRESSION,
    NODE_CALL_EXPRESSION,
    NODE_LITERAL,
    NODE_IDENTIFIER,
    NODE_ASSIGNMENT_EXPRESSION,
    NODE_DOT_EXPRESSION
};

// Base AST node
struct AstNode {
    NodeType type;
    Token token;
    
    AstNode(NodeType t) : type(t) {}
    virtual ~AstNode() = default;
    virtual std::string toString() const = 0;
};

// Forward declarations
struct ExpressionNode;
struct StatementNode;

// Program node (root)
struct ProgramNode : public AstNode {
    std::vector<std::shared_ptr<AstNode>> statements;
    
    ProgramNode() : AstNode(NODE_PROGRAM) {}
    std::string toString() const override { return "Program"; }
};

// Expression nodes
struct ExpressionNode : public AstNode {
    ExpressionNode(NodeType t) : AstNode(t) {}
};

struct LiteralNode : public ExpressionNode {
    std::string value;
    
    LiteralNode() : ExpressionNode(NODE_LITERAL) {}
    std::string toString() const override { return "Literal(" + value + ")"; }
};

struct IdentifierNode : public ExpressionNode {
    IdentifierNode() : ExpressionNode(NODE_IDENTIFIER) {}
    std::string toString() const override { return "Identifier(" + token.lexeme + ")"; }
};

struct BinaryExpressionNode : public ExpressionNode {
    std::shared_ptr<ExpressionNode> left;
    std::shared_ptr<ExpressionNode> right;
    
    BinaryExpressionNode() : ExpressionNode(NODE_BINARY_EXPRESSION) {}
    std::string toString() const override { return "BinaryExpression"; }
};

struct UnaryExpressionNode : public ExpressionNode {
    std::shared_ptr<ExpressionNode> operand;
    
    UnaryExpressionNode() : ExpressionNode(NODE_UNARY_EXPRESSION) {}
    std::string toString() const override { return "UnaryExpression"; }
};

struct CallExpressionNode : public ExpressionNode {
    std::shared_ptr<ExpressionNode> callee;
    std::vector<std::shared_ptr<ExpressionNode>> arguments;
    
    CallExpressionNode() : ExpressionNode(NODE_CALL_EXPRESSION) {}
    std::string toString() const override { return "CallExpression"; }
};

struct AssignmentExpressionNode : public ExpressionNode {
    std::shared_ptr<ExpressionNode> target;
    std::shared_ptr<ExpressionNode> value;
    
    AssignmentExpressionNode() : ExpressionNode(NODE_ASSIGNMENT_EXPRESSION) {}
    std::string toString() const override { return "AssignmentExpression"; }
};

struct DotExpressionNode : public ExpressionNode {
    std::shared_ptr<ExpressionNode> object;
    std::shared_ptr<IdentifierNode> member;
    
    DotExpressionNode() : ExpressionNode(NODE_DOT_EXPRESSION) {}
    std::string toString() const override { return "DotExpression"; }
};

// Statement nodes
struct StatementNode : public AstNode {
    StatementNode(NodeType t) : AstNode(t) {}
};

struct AssignmentStatementNode : public StatementNode {
    std::shared_ptr<ExpressionNode> target;
    std::shared_ptr<ExpressionNode> value;
    
    AssignmentStatementNode() : StatementNode(NODE_ASSIGNMENT_STATEMENT) {}
    std::string toString() const override { return "AssignmentStatement"; }
};

struct IfStatementNode : public StatementNode {
    std::shared_ptr<ExpressionNode> condition;
    std::vector<std::shared_ptr<AstNode>> thenBranch;
    std::vector<std::shared_ptr<AstNode>> elseBranch;
    
    IfStatementNode() : StatementNode(NODE_IF_STATEMENT) {}
    std::string toString() const override { return "IfStatement"; }
};

struct WhileStatementNode : public StatementNode {
    std::shared_ptr<ExpressionNode> condition;
    std::vector<std::shared_ptr<AstNode>> body;
    
    WhileStatementNode() : StatementNode(NODE_WHILE_STATEMENT) {}
    std::string toString() const override { return "WhileStatement"; }
};

struct FunctionDefinitionNode : public StatementNode {
    std::shared_ptr<IdentifierNode> name;
    std::vector<std::shared_ptr<IdentifierNode>> parameters;
    std::vector<std::shared_ptr<AstNode>> body;
    
    FunctionDefinitionNode() : StatementNode(NODE_FUNCTION_DEFINITION) {}
    std::string toString() const override { return "FunctionDefinition"; }
};

struct ReturnStatementNode : public StatementNode {
    std::shared_ptr<ExpressionNode> value;
    
    ReturnStatementNode() : StatementNode(NODE_RETURN_STATEMENT) {}
    std::string toString() const override { return "ReturnStatement"; }
};

struct ClassDefinitionNode : public StatementNode {
    std::shared_ptr<IdentifierNode> name;
    std::vector<std::shared_ptr<IdentifierNode>> baseClasses;
    std::vector<std::shared_ptr<AstNode>> body;
    
    ClassDefinitionNode() : StatementNode(NODE_CLASS_DEFINITION) {}
    std::string toString() const override { return "ClassDefinition"; }
};

struct PrintStatementNode : public StatementNode {
    std::shared_ptr<ExpressionNode> expression;
    
    PrintStatementNode() : StatementNode(NODE_PRINT_STATEMENT) {}
    std::string toString() const override { return "PrintStatement"; }
};

struct ExpressionStatementNode : public StatementNode {
    std::shared_ptr<ExpressionNode> expression;
    
    ExpressionStatementNode() : StatementNode(NODE_EXPRESSION_STATEMENT) {}
    std::string toString() const override { return "ExpressionStatement"; }
};

#endif

