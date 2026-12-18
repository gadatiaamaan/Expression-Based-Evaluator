#include "Calculator.h"

#include "Converter.h"
#include "Stack.h"
#include "StackCommands.h"

Result calculate(const std::string& expression) {
    Stack<long long> numbers;
    StackCommandFactory factory(numbers);
    const Postfix commands = toPostfix(expression, factory);

    std::string postfix;
    for (const auto& command : commands) {
        command->execute();
        postfix += (postfix.empty() ? "" : " ") + command->symbol();
    }
    return {numbers.pop(), postfix};
}
