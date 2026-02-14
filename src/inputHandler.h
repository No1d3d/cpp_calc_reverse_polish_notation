#ifndef CALCULATOR_INPUT_HANDLER_H_
#define CALCULATOR_INPUT_HANDLER_H_

#include <iostream>
#include <string>

#define DEBUG 1

// Singleton class to handle inputs in the application 
class CalculatorInputHandler {
private:
    std::string expression;
    CalculatorInputHandler();
    ~CalculatorInputHandler();

public:
    static CalculatorInputHandler& instance();

    // Remove copy operator
    CalculatorInputHandler(const CalculatorInputHandler&) = delete;
    // Remove assignment operator
    CalculatorInputHandler& operator=(const CalculatorInputHandler&) = delete;
    // Remove move semantics
    CalculatorInputHandler(CalculatorInputHandler&&) = delete;
    CalculatorInputHandler& operator=(CalculatorInputHandler&&) = delete;

    void handleUserInput();
    std::string getExpression() const;

};

#endif// CALCULATOR_INPUT_HANDLER_H_