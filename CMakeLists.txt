cmake_minimum_required(VERSION 3.10)

project(python_to_cpp_compiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Lexer files
set(LEXER_SRCS
    lexer/lexer.cpp
)

# Parser files
set(PARSER_SRCS
    parser/parser.cpp
)

# Semantic Analyzer files
set(SEMANTIC_ANALYZER_SRCS
    semantic_analyzer/symbol_table.cpp
    semantic_analyzer/semantic_analyzer.cpp
)

# Code Generator files
set(CODE_GENERATOR_SRCS
    code_generator/code_generator.cpp
)

# Runtime files
set(RUNTIME_SRCS
    runtime/runtime.cpp
    runtime/python_list.cpp
    runtime/python_dict.cpp
    runtime/builtin_functions.cpp
)

# Main application file
set(MAIN_SRCS
    main.cpp
)

add_executable(python_to_cpp_compiler
    ${LEXER_SRCS}
    ${PARSER_SRCS}
    ${SEMANTIC_ANALYZER_SRCS}
    ${CODE_GENERATOR_SRCS}
    ${RUNTIME_SRCS}
    ${MAIN_SRCS}
)

target_include_directories(python_to_cpp_compiler PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/lexer
    ${CMAKE_CURRENT_SOURCE_DIR}/parser
    ${CMAKE_CURRENT_SOURCE_DIR}/semantic_analyzer
    ${CMAKE_CURRENT_SOURCE_DIR}/code_generator
    ${CMAKE_CURRENT_SOURCE_DIR}/runtime
)


