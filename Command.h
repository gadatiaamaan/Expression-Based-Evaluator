#ifndef COMMAND_H
#define COMMAND_H

#include <memory>
#include <string>

// One step of a calculation (Command pattern). The calculator runs a list of
// these without knowing what each one does.
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual std::string symbol() const = 0;
};

// Creates the commands (Abstract Factory pattern). The converter only knows
// this interface, so it doesn't depend on how or where results are computed.
class CommandFactory {
public:
    using CommandPointer = std::unique_ptr<Command>;

    virtual ~CommandFactory() = default;
    virtual CommandPointer createNumber(long long value) = 0;
    virtual CommandPointer createAdd() = 0;
    virtual CommandPointer createSubtract() = 0;
    virtual CommandPointer createMultiply() = 0;
    virtual CommandPointer createDivide() = 0;
    virtual CommandPointer createModulo() = 0;
    virtual CommandPointer createNegate() = 0;
};

#endif
