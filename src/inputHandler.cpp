#include "inputHandler.h"

CalculatorInputHandler::CalculatorInputHandler() {
    if (DEBUG == 1) {
        std::cout << "DEBUG | Created CalculatorInputHandler instance.\n";
    }
}

CalculatorInputHandler::~CalculatorInputHandler() {
    if (DEBUG == 1) {
        std::cout << "DEBUG | Deleted CalculatorInputHandler instance.\n";
    }
}

CalculatorInputHandler& CalculatorInputHandler::instance() {
    static CalculatorInputHandler instance;
    return instance; 
}

void CalculatorInputHandler::handleUserInput() {
    std::getline(std::cin, expression);
    if (DEBUG == 1) {
        std::cout << "DEBUG | user input : " << expression << std::endl;
    }
}

std::string CalculatorInputHandler::getExpression() const {
    return expression;
}
