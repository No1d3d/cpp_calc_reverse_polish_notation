#include "calculator.h"


double Calculator::toNumber(const std::string& number_str) {
    return std::stod(number_str);
}

Calculator::Calculator(const std::vector<std::string>& RPN_expr) {
    if (DEBUG == 1) {
        std::cout << "DEBUG | Created Calculator instance." << std::endl;
    }
    expression = RPN_expr;
}

Calculator::~Calculator() {
    if (DEBUG == 1) {
        std::cout << "DEBUG | Deleted Calculator instance." << std::endl;
    }
}

double Calculator::calculate(const double& left, const double& right, const std::string& oper) {
    if (oper == "+") {
        return left + right;
    } else if (oper == "-") {
        return right - left;
    } else if (oper == "*") {
        return left * right;
    } else if (oper == "^") {
        return pow(right, left);
    } else if (oper == "/") {
        if (right == 0) {
            std::cout << "DIVISION BY ZERO IS PROHIBITED!" << std::endl;
            exit;
        }
        return right / left;
    }
    return -1;
}

void Calculator::countExpressionResult() {
    std::stack<double> calc_stack;
    for (auto elem : expression) {
        if (elem == "+" || elem == "-" || elem == "*" || elem == "/" || elem == "^") {
            double left = calc_stack.top();
            calc_stack.pop();
            double right = calc_stack.top();
            calc_stack.pop();
            calc_stack.push(calculate(left, right, elem));
        } else {
            calc_stack.push(std::stod(elem));
        }
    }
    if (DEBUG == 1) {
        if (calc_stack.size() != 1) {
            std::cout << "DEBUG | ERROR WHILE CALCULATING!!!\n\tSTACK DOES NOT CONTAIN PRECISELY ONE ELEMENT!\n";
        }
    }
    result = calc_stack.top();
}

double Calculator::getResult() const {
    if (DEBUG == 1) {
        std::cout << "RESULT: " << result << "\n";
    }
    return result;
}

