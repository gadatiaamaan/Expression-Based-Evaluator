#ifndef EXPRESSION_ERROR_H
#define EXPRESSION_ERROR_H

#include <stdexcept>

// The expression can't be read or calculated. The message is written for the
// person who typed it.
class ExpressionError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

#endif
