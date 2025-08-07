#include "lexer.h"
#include <iostream>
#include <cctype>

Lexer::Lexer(const std::string& source) : source(source) {
    initKeywords();
    indentStack.push_back(0); // Start with no indentation
}

void Lexer::initKeywords() {
    keywords["and"] = TOKEN_AND;
    keywords["class"] = TOKEN_CLASS;
    keywords["else"] = TOKEN_ELSE;
    keywords["False"] = TOKEN_FALSE;
    keywords["for"] = TOKEN_FOR;
    keywords["def"] = TOKEN_DEF;
    keywords["if"] = TOKEN_IF;
    keywords["None"] = TOKEN_NONE;
    keywords["or"] = TOKEN_OR;
    keywords["print"] = TOKEN_PRINT;
    keywords["return"] = TOKEN_RETURN;
    keywords["True"] = TOKEN_TRUE;
    keywords["while"] = TOKEN_WHILE;
    keywords["elif"] = TOKEN_ELIF;
    keywords["import"] = TOKEN_IMPORT;
    keywords["from"] = TOKEN_FROM;
    keywords["as"] = TOKEN_AS;
    keywords["pass"] = TOKEN_PASS;
    keywords["break"] = TOKEN_BREAK;
    keywords["continue"] = TOKEN_CONTINUE;
}

std::vector<Token> Lexer::tokenize() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }

    // Handle any remaining dedents at the end of file
    while (indentStack.size() > 1) {
        indentStack.pop_back();
        addToken(TOKEN_DEDENT);
    }

    addToken(TOKEN_EOF);
    return tokens;
}

bool Lexer::isAtEnd() {
    return current >= source.length();
}

char Lexer::advance() {
    column++;
    return source[current++];
}

bool Lexer::match(char expected) {
    if (isAtEnd()) return false;
    if (source[current] != expected) return false;

    current++;
    column++;
    return true;
}

char Lexer::peek() {
    if (isAtEnd()) return '\0';
    return source[current];
}

char Lexer::peekNext() {
    if (current + 1 >= source.length()) return '\0';
    return source[current + 1];
}

void Lexer::addToken(TokenType type) {
    std::string text = source.substr(start, current - start);
    tokens.push_back({type, text, line, column - text.length()});
}

void Lexer::addToken(TokenType type, const std::string& literal) {
    tokens.push_back({type, literal, line, column - literal.length()});
}

void Lexer::scanToken() {
    char c = advance();

    switch (c) {
        case '(': addToken(TOKEN_LEFT_PAREN); break;
        case ')': addToken(TOKEN_RIGHT_PAREN); break;
        case '{': addToken(TOKEN_LEFT_BRACE); break;
        case '}': addToken(TOKEN_RIGHT_BRACE); break;
        case '[': addToken(TOKEN_LEFT_BRACKET); break;
        case ']': addToken(TOKEN_RIGHT_BRACKET); break;
        case ',': addToken(TOKEN_COMMA); break;
        case '.': addToken(TOKEN_DOT); break;
        case '-':
            if (match('>')) {
                addToken(TOKEN_ARROW);
            } else {
                addToken(TOKEN_MINUS);
            }
            break;
        case '+': addToken(TOKEN_PLUS); break;
        case ';': addToken(TOKEN_SEMICOLON); break;
        case '*': addToken(TOKEN_STAR); break;
        case '%': addToken(TOKEN_MODULO); break;
        case ':': addToken(TOKEN_COLON); break;
        case '!':
            addToken(match('=') ? TOKEN_BANG_EQUAL : TOKEN_BANG);
            break;
        case '=':
            addToken(match('=') ? TOKEN_EQUAL_EQUAL : TOKEN_EQUAL);
            break;
        case '<':
            addToken(match('=') ? TOKEN_LESS_EQUAL : TOKEN_LESS);
            break;
        case '>':
            addToken(match('=') ? TOKEN_GREATER_EQUAL : TOKEN_GREATER);
            break;
        case '/':
            if (match('/')) {
                // A comment goes until the end of the line.
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TOKEN_SLASH);
            }
            break;
        case ' ':
        case '\r':
        case '\t':
            // Ignore whitespace.
            break;
        case '\n':
            line++;
            column = 1;
            handleIndentation();
            break;
        case '"': string(); break;
        case '\'': string(); break;
        default:
            if (std::isdigit(c)) {
                number();
            } else if (std::isalpha(c) || c == '_') {
                identifier();
            } else {
                // Unexpected character.
                addToken(TOKEN_ERROR);
            }
            break;
    }
}

void Lexer::string() {
    char quote = source[current - 1]; // Remember the opening quote
    while (peek() != quote && !isAtEnd()) {
        if (peek() == '\n') {
            line++;
            column = 1;
        }
        advance();
    }

    if (isAtEnd()) {
        addToken(TOKEN_ERROR);
        return;
    }

    // The closing quote.
    advance();

    // Trim the surrounding quotes.
    std::string value = source.substr(start + 1, current - start - 2);
    addToken(TOKEN_STRING, value);
}

void Lexer::number() {
    while (std::isdigit(peek())) advance();

    // Look for a fractional part.
    if (peek() == '.' && std::isdigit(peekNext())) {
        // Consume the "."
        advance();

        while (std::isdigit(peek())) advance();
    }

    std::string value = source.substr(start, current - start);
    addToken(TOKEN_NUMBER, value);
}

void Lexer::identifier() {
    while (std::isalnum(peek()) || peek() == '_') advance();

    std::string text = source.substr(start, current - start);
    TokenType type = keywords.count(text) ? keywords[text] : TOKEN_IDENTIFIER;
    addToken(type);
}

void Lexer::handleIndentation() {
    // Skip empty lines and lines with only whitespace
    int tempCurrent = current;
    int tempColumn = column;
    while (tempCurrent < source.length() && (source[tempCurrent] == ' ' || source[tempCurrent] == '\t')) {
        tempCurrent++;
        tempColumn++;
    }
    
    // If it's an empty line or comment, skip indentation handling
    if (tempCurrent >= source.length() || source[tempCurrent] == '\n' || source[tempCurrent] == '#') {
        return;
    }

    // Count indentation
    int currentIndent = 0;
    while (current < source.length() && (source[current] == ' ' || source[current] == '\t')) {
        if (source[current] == ' ') {
            currentIndent++;
        } else { // tab
            currentIndent += 4; // Treat tab as 4 spaces
        }
        advance();
    }

    std::cout << "DEBUG: Line " << line << ", currentIndent: " << currentIndent << ", indentStack.back(): " << indentStack.back() << std::endl;

    if (currentIndent > indentStack.back()) {
        indentStack.push_back(currentIndent);
        addToken(TOKEN_INDENT);
        std::cout << "DEBUG: INDENT added. New indentStack.back(): " << indentStack.back() << std::endl;
    } else if (currentIndent < indentStack.back()) {
        while (indentStack.size() > 1 && currentIndent < indentStack.back()) {
            indentStack.pop_back();
            addToken(TOKEN_DEDENT);
            std::cout << "DEBUG: DEDENT added. New indentStack.back(): " << indentStack.back() << std::endl;
        }
        
        if (currentIndent != indentStack.back()) {
            // Indentation error
            addToken(TOKEN_ERROR);
        }
    }
}

