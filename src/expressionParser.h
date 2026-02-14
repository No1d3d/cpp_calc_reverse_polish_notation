#ifndef CALCULATOR_EXPRESSION_PARSER_H_
#define CALCULATOR_EXPRESSION_PARSER_H_

#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <stdexcept>

#define DEBUG 1

struct OperatorInfo {
    int precedence;
    bool rightAssociative;
};

class ExpressionParser {
private:
    std::string expression;
    std::vector<std::string> RPN_expression;
    bool correctSymbol(char symbol);
    ExpressionParser *parser{nullptr};

public:
    ExpressionParser(const std::string& input_string);
    ~ExpressionParser();

    ExpressionParser(const ExpressionParser&) = delete;
    ExpressionParser& operator=(const ExpressionParser&) = delete;
    
    ExpressionParser(ExpressionParser&& other) noexcept : parser(other.parser) {
        other.parser = nullptr;
    }

    ExpressionParser& operator=(ExpressionParser&& other) noexcept {
        if (this != &other) {
            parser = other.parser;
            other.parser = nullptr;
        }
        return *this;
    }

    void parseExpression();
    std::vector<std::string> get_RPN_expression() const;
};

#endif// CALCULATOR_EXPRESSION_PARSER_H_