#include "../Calculator.h"
#include "../Converter.h"
#include "../ExpressionError.h"
#include "../Stack.h"

#include <initializer_list>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>

namespace {

int failures = 0;
int checks = 0;

void check(bool passed, const std::string& name) {
    ++checks;
    if (!passed) {
        ++failures;
        std::cout << "FAIL  " << name << "\n";
    }
}

void checkValue(const std::string& expression, long long expected) {
    try {
        const long long value = calculate(expression).value;
        check(value == expected, expression + " gave " + std::to_string(value));
    } catch (const ExpressionError& error) {
        check(false, expression + " failed: " + error.what());
    }
}

void checkError(const std::string& expression, const std::string& expected) {
    try {
        check(false, expression + " gave " + std::to_string(calculate(expression).value));
    } catch (const ExpressionError& error) {
        check(error.what() == expected, expression + " failed with: " + error.what());
    }
}

void testValues() {
    checkValue("42", 42);
    checkValue("2 + 3 * 4", 14);
    checkValue("(2 + 3) * 4", 20);
    checkValue("10 - 4 - 3", 3);
    checkValue("100 / 10 / 5", 2);
    checkValue("2 * 3 % 4", 2);
    checkValue("((((7))))", 7);
    checkValue("7 / 2", 3);
    checkValue("-7 / 2", -3);
    checkValue("-7 % 3", -1);
}

void testSpacing() {
    checkValue("2+3*4", 14);
    checkValue("2 + 3 ", 5);
    checkValue("\t 2  +\t3 \r", 5);
    checkValue("2-3", -1);
}

void testNegatives() {
    checkValue("-5", -5);
    checkValue("2 * -3", -6);
    checkValue("2 - -3", 5);
    checkValue("--3", 3);
    checkValue("-(2 + 3) * 2", -10);
}

void testPostfix() {
    check(calculate("2 + 3 * 4").postfix == "2 3 4 * +", "postfix follows precedence");
    check(calculate("(2 + 3) * 4").postfix == "2 3 + 4 *", "postfix follows parentheses");
    check(calculate("10 - 4 - 3").postfix == "10 4 - 3 -", "postfix goes from left to right");
    check(calculate("2 * -3").postfix == "2 3 neg *", "postfix shows negation");
}

void testInvalidExpressions() {
    checkError("", "Please enter an expression");
    checkError("   ", "Please enter an expression");
    checkError("1 +", "Expected a number at the end");
    checkError("-", "Expected a number at the end");
    checkError("(", "Expected a number at the end");
    checkError("* 2", "Expected a number at position 1");
    checkError("1 + * 2", "Expected a number at position 5");
    checkError("()", "Expected a number at position 2");
    checkError("1 2", "Expected an operator at position 3");
    checkError("2(3)", "Expected an operator at position 2");
    checkError("(2)3", "Expected an operator at position 4");
    checkError("1 + 2)", "There is no ( to match the ) at position 6");
    checkError("3 * (1 + 2", "There is no ) to match the ( at position 5");
    checkError("2 & 3", "Unexpected character at position 3");
    checkError("2 n 3", "Unexpected character at position 3");
    checkError("1.5", "Only whole numbers are supported, but there is a decimal point at position 2");
}

void testLimits() {
    const std::string max = "9223372036854775807";
    const std::string min = "(-" + max + " - 1)";
    checkValue(max, 9223372036854775807LL);
    checkValue(min, -9223372036854775807LL - 1);
    checkValue(min + " % -1", 0);
    checkValue("-1 * " + max, -9223372036854775807LL);
    checkValue("4611686018427387904 * -2", -9223372036854775807LL - 1);
    checkError("9223372036854775808", "The number is too large at position 1");
    for (const std::string& expression :
         std::initializer_list<std::string>{max + " + 1", min + " - 1", "0 - " + min, "-" + min, min + " / -1", min + " * -1",
                                             "-1 * " + min, max + " * 2", max + " * -2", "-2 * " + max, "3037000500 * 3037000500"}) {
        checkError(expression, "The result is too large");
    }
    checkError("1 / 0", "Can't divide by zero");
    checkError("5 % (2 - 2)", "Can't divide by zero");
}

void testVeryLongExpressions() {
    const std::size_t depth = 100000;
    checkValue(std::string(depth, '(') + "1" + std::string(depth, ')'), 1);
    checkValue(std::string(depth, '-') + "1", 1);
    std::string sum = "0";
    for (std::size_t i = 0; i < depth; ++i) {
        sum += "+1";
    }
    checkValue(sum, static_cast<long long>(depth));
}

// Random expressions, built together with their answer. Parentheses are only
// added where they're needed, so this tests precedence and left-to-right order.
struct Expression {
    std::string text;
    long long value;
    int precedence;
};

std::string wrap(const Expression& expression, int lowest) {
    return expression.precedence < lowest ? "(" + expression.text + ")" : expression.text;
}

Expression randomExpression(std::mt19937& random, int depth) {
    if (depth == 0 || random() % 4 == 0) {
        const long long value = random() % 10;
        return {std::to_string(value), value, 4};
    }
    const Expression left = randomExpression(random, depth - 1);
    if (random() % 6 == 0) {
        return {"-" + wrap(left, 3), -left.value, 3};
    }
    const Expression right = randomExpression(random, depth - 1);
    const char symbol = right.value == 0 ? "+-*"[random() % 3] : "+-*/%"[random() % 5];
    const int precedence = symbol == '+' || symbol == '-' ? 1 : 2;
    const std::string space = random() % 2 == 0 ? " " : "";
    const std::string text = wrap(left, precedence) + space + symbol + space + wrap(right, precedence + 1);
    switch (symbol) {
        case '+': return {text, left.value + right.value, precedence};
        case '-': return {text, left.value - right.value, precedence};
        case '*': return {text, left.value * right.value, precedence};
        case '/': return {text, left.value / right.value, precedence};
        default: return {text, left.value % right.value, precedence};
    }
}

void testRandomExpressions() {
    std::mt19937 random(42);
    bool passed = true;
    for (int i = 0; i < 10000 && passed; ++i) {
        const Expression expression = randomExpression(random, 4);  // At most 16 digits multiplied, so it fits
        passed = calculate(expression.text).value == expression.value;
        check(passed, "random expression: " + expression.text);
    }
}

// A second factory, whose commands write text instead of calculating. The
// converter works with it unchanged, which is the point of the interface.
class TextCommand : public Command {
public:
    TextCommand(Stack<std::string>& texts, std::string symbol, int inputs)
        : texts_(texts), symbol_(std::move(symbol)), inputs_(inputs) {}

    void execute() override {
        if (inputs_ == 0) {
            texts_.push(symbol_);
            return;
        }
        const std::string right = texts_.pop();
        texts_.push("(" + (inputs_ == 2 ? texts_.pop() : "") + symbol_ + right + ")");
    }

    std::string symbol() const override { return symbol_; }

private:
    Stack<std::string>& texts_;
    std::string symbol_;
    int inputs_;
};

class TextCommandFactory : public CommandFactory {
public:
    explicit TextCommandFactory(Stack<std::string>& texts) : texts_(texts) {}
    CommandPointer createNumber(long long value) override { return create(std::to_string(value), 0); }
    CommandPointer createAdd() override { return create("+", 2); }
    CommandPointer createSubtract() override { return create("-", 2); }
    CommandPointer createMultiply() override { return create("*", 2); }
    CommandPointer createDivide() override { return create("/", 2); }
    CommandPointer createModulo() override { return create("%", 2); }
    CommandPointer createNegate() override { return create("-", 1); }

private:
    CommandPointer create(const std::string& symbol, int inputs) {
        return std::make_unique<TextCommand>(texts_, symbol, inputs);
    }

    Stack<std::string>& texts_;
};

void testAnotherFactory() {
    Stack<std::string> texts;
    TextCommandFactory factory(texts);
    for (const auto& command : toPostfix("1 + 2 * -3 - 4", factory)) {
        command->execute();
    }
    check(texts.pop() == "((1+(2*(-3)))-4)", "the converter works with another factory");
}

void testArrayAndStack() {
    Array<std::string> array;
    for (int i = 0; i < 100; ++i) {
        array.add(std::to_string(i));
    }
    Array<std::string> copy = array;
    copy[0] = "changed";
    check(array[0] == "0" && copy.size() == 100 && copy[99] == "99", "a copied array is independent");

    const Array<std::string> moved = std::move(copy);
    copy = array;
    check(moved[0] == "changed" && copy[0] == "0", "a moved array can be used again");

    const Array<std::string>& same = array;
    array = same;
    check(array.size() == 100 && array[99] == "99", "an array can be assigned to itself");

    Stack<int> stack;
    bool threw = false;
    try {
        stack.pop();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    stack.push(1);
    stack.push(2);
    check(threw && stack.pop() == 2 && stack.top() == 1 && stack.size() == 1, "a stack returns the last value first");
}

}  // namespace

int main() {
    testValues();
    testSpacing();
    testNegatives();
    testPostfix();
    testInvalidExpressions();
    testLimits();
    testVeryLongExpressions();
    testRandomExpressions();
    testAnotherFactory();
    testArrayAndStack();
    std::cout << checks - failures << " of " << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
