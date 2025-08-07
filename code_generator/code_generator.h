#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include "../parser/ast.h"
#include <string>
#include <fstream>
#include <memory>

class CodeGenerator {
private:
    std::string generateStatement(const std::shared_ptr<AstNode>& node);
    std::string generateExpression(const std::shared_ptr<ExpressionNode>& node);
    std::string generateAssignmentStatement(const std::shared_ptr<AssignmentStatementNode>& node);
    std::string generateIfStatement(const std::shared_ptr<IfStatementNode>& node);
    std::string generateWhileStatement(const std::shared_ptr<WhileStatementNode>& node);
    std::string generateFunctionDefinition(const std::shared_ptr<FunctionDefinitionNode>& node);
    std::string generateReturnStatement(const std::shared_ptr<ReturnStatementNode>& node);
    std::string generateClassDefinition(const std::shared_ptr<ClassDefinitionNode>& node);
    std::string generatePrintStatement(const std::shared_ptr<PrintStatementNode>& node);
    std::string generateExpressionStatement(const std::shared_ptr<ExpressionStatementNode>& node);
    std::string generateBinaryExpression(const std::shared_ptr<BinaryExpressionNode>& node);
    std::string generateUnaryExpression(const std::shared_ptr<UnaryExpressionNode>& node);
    std::string generateCallExpression(const std::shared_ptr<CallExpressionNode>& node);
    std::string generateLiteral(const std::shared_ptr<LiteralNode>& node);
    std::string generateIdentifier(const std::shared_ptr<IdentifierNode>& node);
    std::string generateAssignmentExpression(const std::shared_ptr<AssignmentExpressionNode>& node);
    std::string generateDotExpression(const std::shared_ptr<DotExpressionNode>& node);

public:
    CodeGenerator();
    void generate(const std::shared_ptr<ProgramNode>& ast, const std::string& outputFilePath);
};

#endif

