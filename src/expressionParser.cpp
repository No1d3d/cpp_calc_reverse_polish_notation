#include "expressionParser.h"
#include <iostream>

ExpressionParser::ExpressionParser(const std::string& input_string) {
    if (DEBUG == 1) {
        std::cout << "DEBUG | Created ExpressionParser instance." << std::endl;
    }
    expression = input_string;
    if (DEBUG == 1) {
        std::cout << "DEBUG | Expression is set to: " << expression << std::endl;
        if (expression != input_string) {
            std::cout << "DEBUG | ERROR: expression mismatch with user input\n"
                      << "\texpression: " << expression  << "\tuser_input: " << input_string << std::endl;
        }
    }
}

ExpressionParser::~ExpressionParser() {
    if (DEBUG == 1) {
        std::cout << "DEBUG | Deleted ExpressionParser instance." << std::endl;
    }
}

bool ExpressionParser::correctSymbol(char symbol) {
    if (symbol >= '0' && symbol <= '9' ||
        symbol == '.' ||
        symbol == '(' ||
        symbol == ')' ||
        symbol == '+' ||
        symbol == '-' ||
        symbol == '*' ||
        symbol == '/' ||
        symbol == '^' ||
        symbol == ' '
        ) {
            return true;
    }
    return false;
}

void ExpressionParser::parseExpression() {
    std::unordered_map<char, OperatorInfo> ops = {
        {'+', {2, false}},
        {'-', {2, false}},
        {'*', {3, false}},
        {'/', {3, false}},
        {'^', {4, true}}
    };

    std::vector<std::string> output;
    std::stack<char> opStack;

    auto isOperator = [&](char c) {
        return ops.count(c) > 0;
    };

    auto isUnaryMinus = [&](size_t i) {
        if (expression[i] != '-') return false;
        if (i == 0) return true;
        char prev = expression[i - 1];
        return prev == '(' || isOperator(prev);
    };

    for (size_t i = 0; i < expression.size(); ) {
        if (!correctSymbol(expression[i])) {
            if (DEBUG == 1) {
                std::cout << "DEBUG | Expression parse fail at pos: " << i << " - failed symbol: \"" << expression[i] << "\"" << std::endl;
            }
            throw std::runtime_error("Invalid symbol");
        }

        if (std::isspace(expression[i])) {
            ++i;
            continue;
        }

        if (std::isdigit(expression[i]) ||
            expression[i] == '.' ||
            (expression[i] == '-' && isUnaryMinus(i))) {
            std::string number;
            bool hasDot = false;

            if (expression[i] == '-') {
                number += '-';
                ++i;
            }

            while (i < expression.size()) {
                if (std::isdigit(expression[i])) {
                    number += expression[i++];
                } else if (expression[i] == '.') {
                    if (hasDot) break;
                    hasDot = true;
                    number += expression[i++];
                } else {
                    break;
                }
            }


            if (number == "-" || number == "." || number == "-.") {
                if (DEBUG == 1) {
                    std::cout << "DEBUG | Invalid number format" << std::endl;
                }
                throw std::runtime_error("Invalid number format");
            }

            output.push_back(number);
            continue;
        }

        if (isOperator(expression[i])) {
            char op1 = expression[i];

            while (!opStack.empty()) {
                char op2 = opStack.top();
                if (!isOperator(op2)) break;

                const auto& o1 = ops[op1];
                const auto& o2 = ops[op2];

                if ((o1.rightAssociative && o1.precedence < o2.precedence) ||
                    (!o1.rightAssociative && o1.precedence <= o2.precedence)) {
                    output.push_back(std::string(1, op2));
                    opStack.pop();
                } else {
                    break;
                }
            }

            opStack.push(op1);
            ++i;
            continue;
        }

        if (expression[i] == '(') {
            opStack.push('(');
            ++i;
            continue;
        }

        if (expression[i] == ')') {
            while (!opStack.empty() && opStack.top() != '(') {
                output.push_back(std::string(1, opStack.top()));
                opStack.pop();
            }
            if (opStack.empty()) {
                if (DEBUG == 1) {
                    std::cout << "DEBUG | Parenthesis mismatch!" << std::endl;
                }
                throw std::runtime_error("Mismatched parentheses");
            }
            opStack.pop();
            ++i;
            continue;
        }

        if (DEBUG == 1) {
            std::cout << "DEBUG | Unexpected symbol! " << expression[i] << std::endl;
        }
        throw std::runtime_error(std::string("Unexpected character: ") + expression[i]);
    }

    while (!opStack.empty()) {
        if (opStack.top() == '(') {
            if (DEBUG == 1) {
                std::cout << "DEBUG | Parenthesis mismatch!" << std::endl;
            }
            throw std::runtime_error("Mismatched parentheses");
        }
        output.push_back(std::string(1, opStack.top()));
        opStack.pop();
    }

    RPN_expression = output;

    if (DEBUG == 1) {
        std::cout << "DEBUG | expression: " << expression << "\n\tRPN expression: ";
        for (auto elem : RPN_expression) {
            std::cout << elem << " ";
        }
        std::cout << std::endl;
    }
}

std::vector<std::string> ExpressionParser::get_RPN_expression() const {
    return RPN_expression;
}
