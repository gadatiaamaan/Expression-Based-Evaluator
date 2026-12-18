#include "StackCommands.h"

#include "ExpressionError.h"

#include <limits>

namespace {

constexpr long long kMax = std::numeric_limits<long long>::max();
constexpr long long kMin = std::numeric_limits<long long>::min();

// Signed overflow is undefined behavior in C++, so each operation checks
// whether the result fits before calculating it.
void requireFits(bool fits) {
    if (!fits) {
        throw ExpressionError("The result is too large");
    }
}

long long add(long long left, long long right) {
    requireFits(right > 0 ? left <= kMax - right : left >= kMin - right);
    return left + right;
}

long long subtract(long long left, long long right) {
    requireFits(right > 0 ? left >= kMin + right : left <= kMax + right);
    return left - right;
}

long long multiply(long long left, long long right) {
    if (left > 0) {
        requireFits(right > 0 ? left <= kMax / right : right >= kMin / left);
    } else if (left < 0) {
        requireFits(right > 0 ? left >= kMin / right : right >= kMax / left);
    }
    return left * right;
}

void requireNotZero(long long divisor) {
    if (divisor == 0) {
        throw ExpressionError("Can't divide by zero");
    }
}

long long divide(long long left, long long right) {
    requireNotZero(right);
    requireFits(left != kMin || right != -1);
    return left / right;
}

long long modulo(long long left, long long right) {
    requireNotZero(right);
    return right == -1 ? 0 : left % right;  // kMin % -1 is undefined, though the answer is 0
}

class NumberCommand : public Command {
public:
    NumberCommand(Stack<long long>& numbers, long long value) : numbers_(numbers), value_(value) {}
    void execute() override { numbers_.push(value_); }
    std::string symbol() const override { return std::to_string(value_); }

private:
    Stack<long long>& numbers_;
    long long value_;
};

class NegateCommand : public Command {
public:
    explicit NegateCommand(Stack<long long>& numbers) : numbers_(numbers) {}
    void execute() override { numbers_.push(subtract(0, numbers_.pop())); }
    std::string symbol() const override { return "neg"; }

private:
    Stack<long long>& numbers_;
};

// Every operation on two numbers works the same way, apart from the calculation
class BinaryCommand : public Command {
public:
    using Calculation = long long (*)(long long left, long long right);

    BinaryCommand(Stack<long long>& numbers, std::string symbol, Calculation calculation)
        : numbers_(numbers), symbol_(std::move(symbol)), calculation_(calculation) {}

    void execute() override {
        const long long right = numbers_.pop();  // The right side was pushed last
        const long long left = numbers_.pop();
        numbers_.push(calculation_(left, right));
    }

    std::string symbol() const override { return symbol_; }

private:
    Stack<long long>& numbers_;
    std::string symbol_;
    Calculation calculation_;
};

}  // namespace

using CommandPointer = CommandFactory::CommandPointer;

CommandPointer StackCommandFactory::createNumber(long long value) {
    return std::make_unique<NumberCommand>(numbers_, value);
}

CommandPointer StackCommandFactory::createAdd() {
    return std::make_unique<BinaryCommand>(numbers_, "+", add);
}

CommandPointer StackCommandFactory::createSubtract() {
    return std::make_unique<BinaryCommand>(numbers_, "-", subtract);
}

CommandPointer StackCommandFactory::createMultiply() {
    return std::make_unique<BinaryCommand>(numbers_, "*", multiply);
}

CommandPointer StackCommandFactory::createDivide() {
    return std::make_unique<BinaryCommand>(numbers_, "/", divide);
}

CommandPointer StackCommandFactory::createModulo() {
    return std::make_unique<BinaryCommand>(numbers_, "%", modulo);
}

CommandPointer StackCommandFactory::createNegate() {
    return std::make_unique<NegateCommand>(numbers_);
}
