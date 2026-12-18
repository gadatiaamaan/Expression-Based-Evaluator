#ifndef CONVERTER_H
#define CONVERTER_H

#include "Array.h"
#include "Command.h"

#include <memory>
#include <string>

using Postfix = Array<std::unique_ptr<Command>>;

// Converts an infix expression, such as "2 + 3 * 4", to commands in postfix
// order: 2 3 4 * +. Throws ExpressionError if the expression isn't valid.
Postfix toPostfix(const std::string& expression, CommandFactory& factory);

#endif
