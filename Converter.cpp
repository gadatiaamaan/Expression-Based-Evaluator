#include "Converter.h"

#include "ExpressionError.h"
#include "Stack.h"

#include <charconv>
#include <cstddef>
#include <system_error>

namespace {

// An operator or opening parenthesis that is waiting for its place in the result
struct Waiting {
    char symbol = ' ';
    std::size_t position = 0;
};

constexpr char kNegate = 'n';  // A minus sign in front of a value, as in -5

bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isSpace(char c) { return c == ' ' || (c >= '\t' && c <= '\r'); }

// Higher values are calculated first
int precedence(char symbol) {
    switch (symbol) {
        case '+':
        case '-': return 1;
        case '*':
        case '/':
        case '%': return 2;
        case kNegate: return 3;
        default: return 0;  // An opening parenthesis, which no operator passes
    }
}

std::unique_ptr<Command> createOperator(char symbol, CommandFactory& factory) {
    switch (symbol) {
        case '+': return factory.createAdd();
        case '-': return factory.createSubtract();
        case '*': return factory.createMultiply();
        case '/': return factory.createDivide();
        case '%': return factory.createModulo();
        default: return factory.createNegate();
    }
}

[[noreturn]] void fail(const std::string& problem, std::size_t index) {
    throw ExpressionError(problem + " at position " + std::to_string(index + 1));
}

}  // namespace

// The shunting-yard algorithm. Numbers go straight to the result. Operators
// wait on a stack until everything that has to be calculated first is done.
Postfix toPostfix(const std::string& expression, CommandFactory& factory) {
    Postfix postfix;
    Stack<Waiting> waiting;
    bool needsValue = true;  // Whether a number has to come next, or an operator

    std::size_t i = 0;
    while (i < expression.size()) {
        const char c = expression[i];
        if (isSpace(c)) {
            ++i;
        } else if (isDigit(c)) {
            if (!needsValue) {
                fail("Expected an operator", i);
            }
            long long value = 0;
            const char* const start = expression.data() + i;
            const auto [end, error] = std::from_chars(start, expression.data() + expression.size(), value);
            if (error != std::errc()) {
                fail("The number is too large", i);
            }
            postfix.add(factory.createNumber(value));
            needsValue = false;
            i += static_cast<std::size_t>(end - start);
        } else if (c == '(') {
            if (!needsValue) {
                fail("Expected an operator", i);
            }
            waiting.push({c, i});
            ++i;
        } else if (c == ')') {
            if (needsValue) {
                fail("Expected a number", i);
            }
            while (!waiting.isEmpty() && waiting.top().symbol != '(') {
                postfix.add(createOperator(waiting.pop().symbol, factory));
            }
            if (waiting.isEmpty()) {
                fail("There is no ( to match the )", i);
            }
            waiting.pop();
            ++i;
        } else if (c == '-' && needsValue) {
            waiting.push({kNegate, i});
            ++i;
        } else if (c != kNegate && precedence(c) > 0) {
            if (needsValue) {
                fail("Expected a number", i);
            }
            // Operators of equal precedence go from left to right, so 10 - 4 - 3 is 3
            while (!waiting.isEmpty() && precedence(waiting.top().symbol) >= precedence(c)) {
                postfix.add(createOperator(waiting.pop().symbol, factory));
            }
            waiting.push({c, i});
            needsValue = true;
            ++i;
        } else if (c == '.') {
            fail("Only whole numbers are supported, but there is a decimal point", i);
        } else {
            fail("Unexpected character", i);
        }
    }

    if (needsValue) {
        throw ExpressionError(postfix.isEmpty() && waiting.isEmpty() ? "Please enter an expression"
                                                                     : "Expected a number at the end");
    }
    while (!waiting.isEmpty()) {
        const Waiting next = waiting.pop();
        if (next.symbol == '(') {
            fail("There is no ) to match the (", next.position);
        }
        postfix.add(createOperator(next.symbol, factory));
    }
    return postfix;
}
