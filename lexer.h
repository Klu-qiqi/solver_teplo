#ifndef LEXER_H
#define LEXER_H
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <functional>
#include <map>
#include <stack>
#include <stdexcept>
#include <cctype>

enum class TokenType {
    NUMBER,
    VARIABLE,
    CONSTANT,
    FUNCTION,
    OPERATOR,
    LPAREN,
    RPAREN,
    END
};

struct Token {
    TokenType type;
    std::string value;
    double numberValue;

    Token(TokenType t, const std::string& v = "") : type(t), value(v), numberValue(0) {}
    Token(double num) : type(TokenType::NUMBER), numberValue(num) {}
};

class Lexer {
private:
    std::string input_;
    size_t position_;
    char currentChar_;

    void advance();
    void skipWhitespace();
    Token parseNumber();
    Token parseIdentifier();

public:
    Lexer(){};
    Lexer(const std::string& input);
    Token getNextToken();
};

class MathParser {
private:
    Lexer lexer_;
    Token currentToken_;
    double x_, y_, t_;
    std::string input_;

    void eat(TokenType expectedType);
    double factor();
    double exponent();
    double term();
    double expression();

public:
    MathParser(const std::string& expression)
            : input_(expression), lexer_(expression), x_(0), y_(0), t_(0) {
            currentToken_ = lexer_.getNextToken();
    void setVariables(double x, double y, double t);
    double evaluate();
    std::function<double(double, double, double)> createFunction();
    static bool validateExpression(const std::string& expression);
};

#endif // LEXER_H
