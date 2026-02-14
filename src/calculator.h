#ifndef CALCULATOR_CALCULATOR_H_
#define CALCULATOR_CALCULATOR_H_

#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
#include <stack>
#include <vector>

#define DEBUG 1

class Calculator {
private:
    double result;
    std::vector<std::string> expression;
    double toNumber(const std::string& number_str);

public:
    Calculator(const std::vector<std::string>& RPN_expr);
    ~Calculator();

    void countExpressionResult();
    double calculate(const double& left, const double& right, const std::string& oper);
    double getResult() const;

};

#endif// CALCULATOR_CALCULATOR_H_