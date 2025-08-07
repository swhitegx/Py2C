#include "code_generator.h"
#include "../lexer/token.h" // Include token definitions
#include <iostream>
#include <sstream>
#include <any>

// Helper function to convert std::any to string for C++ code generation
std::string anyToString(const std::any& val) {
    if (val.type() == typeid(int)) {
        return std::to_string(std::any_cast<int>(val));
    } else if (val.type() == typeid(double)) {
        return std::to_string(std::any_cast<double>(val));
    } else if (val.type() == typeid(bool)) {
        return std::any_cast<bool>(val) ? "true" : "false";
    } else if (val.type() == typeid(std::string)) {
        return "\"" + std::any_cast<std::string>(val) + "\"";
    } else {
        return "nullptr"; // Or throw an error for unsupported types
    }
}

// Helper function to get lexeme from an IdentifierNode
std::string getLexeme(const std::shared_ptr<IdentifierNode>& node) {
    if (node) {
        return node->token.lexeme;
    }
    return "";
}

CodeGenerator::CodeGenerator() {
    // Initialize with standard library functions or types if needed
}

void CodeGenerator::generate(const std::shared_ptr<ProgramNode>& ast, const std::string& outputFilePath) {
    std::ofstream outFile(outputFilePath);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open output file " << outputFilePath << std::endl;
        return;
    }

    // Standard C++ headers
    outFile << "#include <iostream>\n";
    outFile << "#include <string>\n";
    outFile << "#include <vector>\n";
    outFile << "#include <map>\n";
    outFile << "#include <any>\n";
    outFile << "#include <functional>\n";
    outFile << "#include \"runtime/runtime.h\"\n"; // Include runtime library
    outFile << "#include \"runtime/python_list.h\"\n";
    outFile << "#include \"runtime/python_dict.h\"\n";
    outFile << "#include \"runtime/builtin_functions.h\"\n";
    outFile << "\n";

    // Generate code for each statement
    for (const auto& stmt : ast->statements) {
        if (stmt->type == NODE_FUNCTION_DEFINITION) {
            outFile << generateFunctionDefinition(std::static_pointer_cast<FunctionDefinitionNode>(stmt));
        } else if (stmt->type == NODE_CLASS_DEFINITION) {
            outFile << generateClassDefinition(std::static_pointer_cast<ClassDefinitionNode>(stmt));
        }
    }

    outFile << "int main() {\n";
    for (const auto& stmt : ast->statements) {
        if (stmt->type != NODE_FUNCTION_DEFINITION && stmt->type != NODE_CLASS_DEFINITION) {
            outFile << "    " << generateStatement(stmt) << ";\n";
        }
    }

    outFile << "    return 0;\n";
    outFile << "}\n";

    outFile.close();
}

std::string CodeGenerator::generateStatement(const std::shared_ptr<AstNode>& node) {
    switch (node->type) {
        case NODE_ASSIGNMENT_STATEMENT: return generateAssignmentStatement(std::static_pointer_cast<AssignmentStatementNode>(node));
        case NODE_IF_STATEMENT: return generateIfStatement(std::static_pointer_cast<IfStatementNode>(node));
        case NODE_WHILE_STATEMENT: return generateWhileStatement(std::static_pointer_cast<WhileStatementNode>(node));
        case NODE_RETURN_STATEMENT: return generateReturnStatement(std::static_pointer_cast<ReturnStatementNode>(node));
        case NODE_PRINT_STATEMENT: return generatePrintStatement(std::static_pointer_cast<PrintStatementNode>(node));
        case NODE_EXPRESSION_STATEMENT: return generateExpressionStatement(std::static_pointer_cast<ExpressionStatementNode>(node));
        default: return "// Unsupported statement type: " + node->toString();
    }
}

std::string CodeGenerator::generateExpression(const std::shared_ptr<ExpressionNode>& node) {
    switch (node->type) {
        case NODE_BINARY_EXPRESSION: return generateBinaryExpression(std::static_pointer_cast<BinaryExpressionNode>(node));
        case NODE_UNARY_EXPRESSION: return generateUnaryExpression(std::static_pointer_cast<UnaryExpressionNode>(node));
        case NODE_CALL_EXPRESSION: return generateCallExpression(std::static_pointer_cast<CallExpressionNode>(node));
        case NODE_LITERAL: return generateLiteral(std::static_pointer_cast<LiteralNode>(node));
        case NODE_IDENTIFIER: return generateIdentifier(std::static_pointer_cast<IdentifierNode>(node));
        case NODE_ASSIGNMENT_EXPRESSION: return generateAssignmentExpression(std::static_pointer_cast<AssignmentExpressionNode>(node));
        case NODE_DOT_EXPRESSION: return generateDotExpression(std::static_pointer_cast<DotExpressionNode>(node));
        default: return "// Unsupported expression type: " + node->toString();
    }
}

std::string CodeGenerator::generateAssignmentStatement(const std::shared_ptr<AssignmentStatementNode>& node) {
    std::string target = generateExpression(node->target);
    std::string value = generateExpression(node->value);
    return target + " = " + value;
}

std::string CodeGenerator::generateIfStatement(const std::shared_ptr<IfStatementNode>& node) {
    std::stringstream ss;
    ss << "if (" << generateExpression(node->condition) << ") {\n";
    for (const auto& stmt : node->thenBranch) {
        ss << "    " << generateStatement(stmt) << ";\n";
    }
    ss << "}";
    if (!node->elseBranch.empty()) {
        ss << " else {\n";
        for (const auto& stmt : node->elseBranch) {
            ss << "    " << generateStatement(stmt) << ";\n";
        }
        ss << "}";
    }
    return ss.str();
}

std::string CodeGenerator::generateWhileStatement(const std::shared_ptr<WhileStatementNode>& node) {
    std::stringstream ss;
    ss << "while (" << generateExpression(node->condition) << ") {\n";
    for (const auto& stmt : node->body) {
        ss << "    " << generateStatement(stmt) << ";\n";
    }
    ss << "}";
    return ss.str();
}

std::string CodeGenerator::generateFunctionDefinition(const std::shared_ptr<FunctionDefinitionNode>& node) {
    std::stringstream ss;
    ss << "std::any " << getLexeme(node->name) << "("; 
    for (size_t i = 0; i < node->parameters.size(); ++i) {
        ss << "const std::any& param_" << getLexeme(node->parameters[i]); 
        if (i < node->parameters.size() - 1) {
            ss << ", ";
        }
    }
    ss << ") {\n";
    // Assign parameters to local scope (or global if no local scope)
    for (size_t i = 0; i < node->parameters.size(); ++i) {
        ss << "    python_runtime::globals[\"" << getLexeme(node->parameters[i]) << "\"] = param_" << getLexeme(node->parameters[i]) << ";\n";
    }
    for (const auto& stmt : node->body) {
        ss << "    " << generateStatement(stmt) << ";\n";
    }
    ss << "}\n\n";
    return ss.str();
}

std::string CodeGenerator::generateReturnStatement(const std::shared_ptr<ReturnStatementNode>& node) {
    if (node->value) {
        return "return " + generateExpression(node->value);
    } else {
        return "return {}";
    }
}

std::string CodeGenerator::generateClassDefinition(const std::shared_ptr<ClassDefinitionNode>& node) {
    std::stringstream ss;
    ss << "class " << getLexeme(node->name); 
    if (!node->baseClasses.empty()) {
        ss << " : ";
        for (size_t i = 0; i < node->baseClasses.size(); ++i) {
            ss << getLexeme(node->baseClasses[i]); 
            if (i < node->baseClasses.size() - 1) {
                ss << ", ";
            }
        }
    }
    ss << " {\npublic:\n";
    for (const auto& stmt : node->body) {
        // Class body can contain function definitions (methods) or assignment statements (class variables)
        if (stmt->type == NODE_FUNCTION_DEFINITION) {
            auto funcDef = std::static_pointer_cast<FunctionDefinitionNode>(stmt);
            ss << "    std::any " << getLexeme(funcDef->name) << "("; 
            for (size_t i = 0; i < funcDef->parameters.size(); ++i) {
                ss << "std::any " << getLexeme(funcDef->parameters[i]); 
                if (i < funcDef->parameters.size() - 1) {
                    ss << ", ";
                }
            }
            ss << ") {\n";
            for (const auto& funcStmt : funcDef->body) {
                ss << "        " << generateStatement(funcStmt) << ";\n";
            }
            ss << "    }\n";
        } else if (stmt->type == NODE_ASSIGNMENT_STATEMENT) {
            auto assignStmt = std::static_pointer_cast<AssignmentStatementNode>(stmt);
            // This is a simplified handling for class variables, might need more complex logic for instance vs class variables
            ss << "    std::any " << generateExpression(assignStmt->target) << " = " << generateExpression(assignStmt->value) << ";\n";
        } else {
            ss << "    // Unsupported class body statement: " << stmt->toString() << ";\n";
        }
    }
    ss << "};\n\n";
    return ss.str();
}

std::string CodeGenerator::generatePrintStatement(const std::shared_ptr<PrintStatementNode>& node) {
    return "python_runtime::print(" + generateExpression(node->expression) + ")";
}

std::string CodeGenerator::generateExpressionStatement(const std::shared_ptr<ExpressionStatementNode>& node) {
    return generateExpression(node->expression);
}

std::string CodeGenerator::generateBinaryExpression(const std::shared_ptr<BinaryExpressionNode>& node) {
    std::string left_expr = generateExpression(node->left);
    std::string right_expr = generateExpression(node->right);

    if (node->token.type == TOKEN_PLUS) {
        return "python_runtime::add(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_MINUS) {
        return "python_runtime::subtract(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_STAR) {
        return "python_runtime::multiply(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_SLASH) {
        return "python_runtime::divide(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_MODULO) {
        return "python_runtime::modulo(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_EQUAL_EQUAL) {
        return "python_runtime::compare_eq(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_BANG_EQUAL) {
        return "python_runtime::compare_ne(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_LESS) {
        return "python_runtime::compare_lt(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_LESS_EQUAL) {
        return "python_runtime::compare_le(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_GREATER) {
        return "python_runtime::compare_gt(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_GREATER_EQUAL) {
        return "python_runtime::compare_ge(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_AND) {
        return "python_runtime::logical_and(" + left_expr + ", " + right_expr + ")";
    } else if (node->token.type == TOKEN_OR) {
        return "python_runtime::logical_or(" + left_expr + ", " + right_expr + ")";
    } else {
        return "// Unsupported operator ";
    }
}

std::string CodeGenerator::generateUnaryExpression(const std::shared_ptr<UnaryExpressionNode>& node) {
    std::string operand_expr = generateExpression(node->operand);

    if (node->token.type == TOKEN_MINUS) {
        return "python_runtime::negate(" + operand_expr + ")";
    } else if (node->token.type == TOKEN_BANG) {
        return "python_runtime::logical_not(" + operand_expr + ")";
    } else {
        return "// Unsupported unary operator ";
    }
}

std::string CodeGenerator::generateCallExpression(const std::shared_ptr<CallExpressionNode>& node) {
    std::stringstream ss;
    std::string callee_str;
    if (node->callee->type == NODE_IDENTIFIER) {
        callee_str = getLexeme(std::static_pointer_cast<IdentifierNode>(node->callee));
        // For function calls, directly call the C++ function instead of using call_function
        ss << callee_str << "(";
        for (size_t i = 0; i < node->arguments.size(); ++i) {
            ss << generateExpression(node->arguments[i]);
            if (i < node->arguments.size() - 1) {
                ss << ", ";
            }
        }
        ss << ")";
    } else if (node->callee->type == NODE_DOT_EXPRESSION) {
        callee_str = generateDotExpression(std::static_pointer_cast<DotExpressionNode>(node->callee));
        ss << "python_runtime::call_function(\"" + callee_str + "\", { ";
        for (size_t i = 0; i < node->arguments.size(); ++i) {
            ss << generateExpression(node->arguments[i]);
            if (i < node->arguments.size() - 1) {
                ss << ", ";
            }
        }
        ss << " })";
    } else {
        ss << "// ERROR: Unsupported callee type";
    }
    return ss.str();
}

std::string CodeGenerator::generateLiteral(const std::shared_ptr<LiteralNode>& node) {
    return anyToString(node->token.lexeme); 
}

std::string CodeGenerator::generateIdentifier(const std::shared_ptr<IdentifierNode>& node) {
    return "python_runtime::globals[\"" + node->token.lexeme + "\"]"; 
}

std::string CodeGenerator::generateAssignmentExpression(const std::shared_ptr<AssignmentExpressionNode>& node) {
    std::string target;
    if (node->target->type == NODE_IDENTIFIER) {
        target = "python_runtime::globals[\"" + std::static_pointer_cast<IdentifierNode>(node->target)->token.lexeme + "\"]"; 
    } else if (node->target->type == NODE_DOT_EXPRESSION) {
        target = generateDotExpression(std::static_pointer_cast<DotExpressionNode>(node->target));
    } else {
        // This case should ideally not be reached if parser correctly handles assignment targets
        return "// ERROR: Invalid assignment target type";
    }
    return "(" + target + " = " + generateExpression(node->value) + ")";
}

std::string CodeGenerator::generateDotExpression(const std::shared_ptr<DotExpressionNode>& node) {
    return generateExpression(node->object) + "." + getLexeme(node->member); 
}


