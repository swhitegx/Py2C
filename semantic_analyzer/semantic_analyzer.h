#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "symbol_table.h"
#include "../parser/ast.h"
#include <memory>
#include <vector>

class SemanticAnalyzer {
private:
    std::shared_ptr<SymbolTable> currentScope;
    std::vector<std::string> errors;

    void enterScope();
    void exitScope();
    void error(const Token& token, const std::string& message);
    
    void analyzeNode(std::shared_ptr<AstNode> node);
    void analyzeProgram(std::shared_ptr<ProgramNode> node);
    void analyzeFunctionDefinition(std::shared_ptr<FunctionDefinitionNode> node);
    void analyzeClassDefinition(std::shared_ptr<ClassDefinitionNode> node);
    void analyzeAssignmentStatement(std::shared_ptr<AssignmentStatementNode> node);
    void analyzeIfStatement(std::shared_ptr<IfStatementNode> node);
    void analyzeWhileStatement(std::shared_ptr<WhileStatementNode> node);
    void analyzeReturnStatement(std::shared_ptr<ReturnStatementNode> node);
    void analyzePrintStatement(std::shared_ptr<PrintStatementNode> node);
    void analyzeExpressionStatement(std::shared_ptr<ExpressionStatementNode> node);
    void analyzeExpression(std::shared_ptr<ExpressionNode> node);
    void analyzeBinaryExpression(std::shared_ptr<BinaryExpressionNode> node);
    void analyzeUnaryExpression(std::shared_ptr<UnaryExpressionNode> node);
    void analyzeCallExpression(std::shared_ptr<CallExpressionNode> node);
    void analyzeLiteral(std::shared_ptr<LiteralNode> node);
    void analyzeIdentifier(std::shared_ptr<IdentifierNode> node);
    void analyzeAssignmentExpression(std::shared_ptr<AssignmentExpressionNode> node);
    void analyzeDotExpression(std::shared_ptr<DotExpressionNode> node);

public:
    SemanticAnalyzer();
    void analyze(std::shared_ptr<ProgramNode> ast);
    bool hasErrors() const { return !errors.empty(); }
    const std::vector<std::string>& getErrors() const { return errors; }
};

#endif

