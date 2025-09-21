#include "lexer.h"

void Lexer::advance() {
    if (position_ < input_.size()) {
        currentChar_ = input_[position_++];
    } else {
        currentChar_ = '\0';
    }
}

void Lexer::skipWhitespace() {
    while (currentChar_ != '\0' && std::isspace(currentChar_)) {
        advance();
    }
}

Token Lexer::parseNumber() {
    std::string numberStr;
    bool hasDecimal = false;
    bool hasExponent = false;

    while (currentChar_ != '\0' &&
           (std::isdigit(currentChar_) || currentChar_ == '.' ||
            currentChar_ == 'e' || currentChar_ == 'E' ||
            currentChar_ == '+' || currentChar_ == '-')) {

        if (currentChar_ == '.') {
            if (hasDecimal) throw std::runtime_error("Invalid number format");
            hasDecimal = true;
        }
        else if (currentChar_ == 'e' || currentChar_ == 'E') {
            if (hasExponent) throw std::runtime_error("Invalid number format");
            hasExponent = true;
            numberStr += 'e'; // normalize to lowercase e
            advance();
            continue;
        }

        numberStr += currentChar_;
        advance();
    }

    try {
        return Token(std::stod(numberStr));
    } catch (...) {
        throw std::runtime_error("Invalid number: " + numberStr);
    }
}

Token Lexer::parseIdentifier() {
    std::string identifier;

    while (currentChar_ != '\0' &&
           (std::isalpha(currentChar_) || currentChar_ == '_')) {
        identifier += currentChar_;
        advance();
    }

    // Проверяем функции и константы
    if (identifier == "sin" || identifier == "cos" ||
        identifier == "exp" || identifier == "sqrt") {
        return Token(TokenType::FUNCTION, identifier);
    } else if (identifier == "pi") {
        return Token(TokenType::CONSTANT, identifier);
    } else if (identifier == "x" || identifier == "y" || identifier == "t") {
        return Token(TokenType::VARIABLE, identifier);
    }

    throw std::runtime_error("Unknown identifier: " + identifier);
}

Lexer::Lexer(const std::string& input) : input_(input), position_(0) {
    advance();
}

Token Lexer::getNextToken() {
    skipWhitespace();

    if (currentChar_ == '\0') {
        return Token(TokenType::END);
    }

    if (std::isdigit(currentChar_) || currentChar_ == '.') {
        return parseNumber();
    }

    if (std::isalpha(currentChar_)) {
        return parseIdentifier();
    }

    if (currentChar_ == '+') {
        advance();
        return Token(TokenType::OPERATOR, "+");
    }

    if (currentChar_ == '-') {
        advance();
        return Token(TokenType::OPERATOR, "-");
    }

    if (currentChar_ == '*') {
        advance();
        return Token(TokenType::OPERATOR, "*");
    }

    if (currentChar_ == '/') {
        advance();
        return Token(TokenType::OPERATOR, "/");
    }

    if (currentChar_ == '^') {
        advance();
        return Token(TokenType::OPERATOR, "^");
    }

    if (currentChar_ == '(') {
        advance();
        return Token(TokenType::LPAREN, "(");
    }

    if (currentChar_ == ')') {
        advance();
        return Token(TokenType::RPAREN, ")");
    }

    throw std::runtime_error("Unexpected character: " + std::string(1, currentChar_));
}

void MathParser::eat(TokenType expectedType) {
    if (currentToken_.type == expectedType) {
        currentToken_ = lexer_.getNextToken();
    } else {
        throw std::runtime_error("Unexpected token. Expected: " +
            std::to_string(static_cast<int>(expectedType)) +
            ", got: " + std::to_string(static_cast<int>(currentToken_.type)));
    }
}

double MathParser::factor() {
    Token token = currentToken_;

    if (token.type == TokenType::NUMBER) {
        eat(TokenType::NUMBER);
        return token.numberValue;
    }
    else if (token.type == TokenType::VARIABLE) {
        std::string varName = token.value;
        eat(TokenType::VARIABLE);
        if (varName == "x") return x_;
        if (varName == "y") return y_;
        if (varName == "t") return t_;
        throw std::runtime_error("Unknown variable: " + varName);
    }
    else if (token.type == TokenType::CONSTANT) {
        std::string constName = token.value;
        eat(TokenType::CONSTANT);
        if (constName == "pi") return M_PI;
        throw std::runtime_error("Unknown constant: " + constName);
    }
    else if (token.type == TokenType::LPAREN) {
        eat(TokenType::LPAREN);
        double result = expression();
        eat(TokenType::RPAREN);
        return result;
    }
    else if (token.type == TokenType::FUNCTION) {
        std::string funcName = token.value;
        eat(TokenType::FUNCTION);
        eat(TokenType::LPAREN);
        double arg = expression();
        eat(TokenType::RPAREN);

        if (funcName == "sin") return std::sin(arg);
        if (funcName == "cos") return std::cos(arg);
        if (funcName == "exp") return std::exp(arg);
        if (funcName == "sqrt") {
            if (arg < 0) throw std::runtime_error("Square root of negative number");
            return std::sqrt(arg);
        }
        throw std::runtime_error("Unknown function: " + funcName);
    }
    else if (token.type == TokenType::OPERATOR && token.value == "-") {
        eat(TokenType::OPERATOR);
        return -factor();
    }
    else if (token.type == TokenType::OPERATOR && token.value == "+") {
        eat(TokenType::OPERATOR);
        return factor();
    }

    throw std::runtime_error("Invalid factor");
}

double MathParser::exponent() {
    double result = factor();

    while (currentToken_.type == TokenType::OPERATOR && currentToken_.value == "^") {
        eat(TokenType::OPERATOR);
        double right = factor();
        result = std::pow(result, right);
    }

    return result;
}

double MathParser::term() {
    double result = exponent();

    while (currentToken_.type == TokenType::OPERATOR &&
           (currentToken_.value == "*" || currentToken_.value == "/")) {
        std::string op = currentToken_.value;
        eat(TokenType::OPERATOR);

        double right = exponent();
        if (op == "*") {
            result *= right;
        } else {
            if (right == 0) throw std::runtime_error("Division by zero");
            result /= right;
        }
    }

    return result;
}

double MathParser::expression() {
    double result = term();

    while (currentToken_.type == TokenType::OPERATOR &&
           (currentToken_.value == "+" || currentToken_.value == "-")) {
        std::string op = currentToken_.value;
        eat(TokenType::OPERATOR);

        double right = term();
        if (op == "+") {
            result += right;
        } else {
            result -= right;
        }
    }

    return result;
}

MathParser::MathParser(const std::string& expression)
    : lexer_(expression), x_(0), y_(0), t_(0) {
    currentToken_ = lexer_.getNextToken();
}

void MathParser::setVariables(double x, double y, double t) {
    x_ = x;
    y_ = y;
    t_ = t;
}

double MathParser::evaluate() {
    double result = expression();
    if (currentToken_.type != TokenType::END) {
        throw std::runtime_error("Unexpected tokens at the end of expression");
    }
    return result;
}

std::function<double(double, double, double)> MathParser::createFunction() {
    std::string exprCopy = input_; // Сохраняем исходное выражение

    return [exprCopy](double x, double y, double t) {
        MathParser parser(exprCopy);
        parser.setVariables(x, y, t);
        return parser.evaluate();
    };
}

bool MathParser::validateExpression(const std::string& expression) {
    try {
        MathParser parser(expression);
        parser.evaluate();
        return true;
    } catch (const std::exception& e) {
        return false;
    } catch (...) {
        return false;
    }
}
