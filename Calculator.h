#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

struct Result {
    long long value;
    std::string postfix;  // The same expression in postfix notation
};

// Calculates an infix expression of whole numbers with + - * / % and
// parentheses. Division drops the remainder, as in C++, so 7 / 2 is 3.
// Throws ExpressionError if the expression can't be read or calculated.
Result calculate(const std::string& expression);

#endif
