#ifndef STACK_COMMANDS_H
#define STACK_COMMANDS_H

#include "Command.h"
#include "Stack.h"

// Creates commands that take their inputs from a stack of whole numbers and
// push their result back onto it. The stack must outlive the commands.
//
// Commands throw ExpressionError when dividing by zero, or when a result
// doesn't fit in 64 bits.
class StackCommandFactory : public CommandFactory {
public:
    explicit StackCommandFactory(Stack<long long>& numbers) : numbers_(numbers) {}

    CommandPointer createNumber(long long value) override;
    CommandPointer createAdd() override;
    CommandPointer createSubtract() override;
    CommandPointer createMultiply() override;
    CommandPointer createDivide() override;
    CommandPointer createModulo() override;
    CommandPointer createNegate() override;

private:
    Stack<long long>& numbers_;
};

#endif
