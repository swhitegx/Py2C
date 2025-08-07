#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <vector>
#include <string>
#include <unordered_map>

class Lexer {
private:
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    int line = 1;
    int column = 1;
    std::vector<int> indentStack;
    std::unordered_map<std::string, TokenType> keywords;

    void initKeywords();
    bool isAtEnd();
    char advance();
    bool match(char expected);
    char peek();
    char peekNext();
    void addToken(TokenType type);
    void addToken(TokenType type, const std::string& literal);
    void scanToken();
    void string();
    void number();
    void identifier();
    void handleIndentation();

public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();
};

#endif

