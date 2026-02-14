#include "application.h"

void runCalculator() {
    CalculatorInputHandler::instance().handleUserInput();
    ExpressionParser exp_parser(CalculatorInputHandler::instance().getExpression());
    exp_parser.parseExpression();
    Calculator calc(exp_parser.get_RPN_expression());
    calc.countExpressionResult();
    calc.getResult();
}