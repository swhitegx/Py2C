#include <iostream>
#include <fstream>
#include <string>
#include <memory>

#include "lexer/lexer.h"
#include "parser/parser.h"
#include "semantic_analyzer/semantic_analyzer.h"
#include "code_generator/code_generator.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <python_file>" << std::endl;
        return 1;
    }

    std::string pythonFilePath = argv[1];
    std::ifstream inputFile(pythonFilePath);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file " << pythonFilePath << std::endl;
        return 1;
    }

    std::string sourceCode((std::istreambuf_iterator<char>(inputFile)), std::istreambuf_iterator<char>());
    inputFile.close();

    Lexer lexer(sourceCode);
    std::vector<Token> tokens = lexer.tokenize();

    Parser parser(tokens);
    std::shared_ptr<ProgramNode> ast = parser.parse();

    SemanticAnalyzer semanticAnalyzer;
    semanticAnalyzer.analyze(ast);
    std::cout << "Semantic analysis completed successfully." << std::endl;

    CodeGenerator codeGenerator;
    std::string outputCppFilePath = pythonFilePath + ".cpp";
    codeGenerator.generate(ast, outputCppFilePath);
    std::cout << "C++ code generated to " << outputCppFilePath << std::endl;

    // Compile the generated C++ code
    std::string compileCommand = "g++ -std=c++17 -o " + pythonFilePath + ".out " + outputCppFilePath + " runtime/runtime.cpp runtime/python_list.cpp runtime/python_dict.cpp runtime/builtin_functions.cpp";
    std::cout << "Compiling generated C++ code: " << compileCommand << std::endl;
    int compileResult = system(compileCommand.c_str());
    if (compileResult != 0) {
        std::cerr << "Error: Failed to compile generated C++ code." << std::endl;
        return 1;
    }
    std::cout << "Generated C++ code compiled successfully." << std::endl;

    // Execute the compiled C++ code
    std::string executeCommand = "./" + pythonFilePath + ".out";
    std::cout << "Executing compiled C++ code: " << executeCommand << std::endl;
    int executeResult = system(executeCommand.c_str());
    if (executeResult != 0) {
        std::cerr << "Error: Failed to execute compiled C++ code." << std::endl;
        return 1;
    }

    return 0;
}

