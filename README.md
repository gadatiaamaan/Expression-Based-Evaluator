# Expression Evaluator

[![CI](https://github.com/gadatiaamaan/Expression-Based-Evaluator/actions/workflows/ci.yml/badge.svg)](https://github.com/gadatiaamaan/Expression-Based-Evaluator/actions/workflows/ci.yml)

A C++17 calculator that reads an expression such as `(2 + 3) * 4`, converts it to postfix notation, and works out the answer. It uses a stack and array written from scratch, and has no dependencies.

**The short version:** the [Overview](docs/OVERVIEW.md) covers what it does and how it's built, in two minutes.

```
> (2 + 3) * 4
Postfix: 2 3 + 4 *
Result:  20

> 3 * (1 + 2
There is no ) to match the ( at position 5
```

## Run it

You need `make` and a C++17 compiler.

```sh
make run        # build and start the calculator
make test       # run the tests
make sanitize   # run the tests with memory and undefined behavior checks
make leakcheck  # run the tests under Valgrind (Linux)
```

To calculate a single expression, for example in a script:

```sh
make
./calculator "(2 + 3) * 4"
```

## What it supports

- `+`, `-`, `*`, `/`, `%`, and parentheses, with the usual order of operations
- Negative numbers and expressions, such as `2 * -3` and `-(2 + 3)`
- Whole numbers up to 64 bits. Division drops the remainder, as in C++, so `7 / 2` is 3.

Spaces are optional. Anything that can't be calculated, such as dividing by zero or a result that doesn't fit, gives a message instead of a wrong answer.

## How it works

1. **Convert.** The shunting-yard algorithm reads the expression once, from left to right. Numbers go straight to the result, and operators wait on a stack until everything that comes first is done. `2 + 3 * 4` becomes `2 3 4 * +`.
2. **Calculate.** Postfix needs no parentheses or order of operations. Each number goes on a stack, and each operator takes its values from the stack and puts its result back.

Both steps take time in proportion to the length of the expression.

## Design

- **Command pattern:** each step of the calculation is an object with an `execute` function, so the calculator runs them without knowing what they do.
- **Abstract Factory pattern:** the converter creates commands through an interface. The tests use this to swap in commands that write text instead of calculating, without changing the converter.
- **Array and Stack:** the array grows by doubling and owns its memory through `std::unique_ptr`, so it can't leak or free the same memory twice.
- **Overflow:** going past the largest whole number is undefined behavior in C++, so every operation checks that its result fits first.

## Files

| File | Contents |
| --- | --- |
| `main.cpp` | Reads expressions and prints results |
| `Calculator` | Runs the two steps |
| `Converter` | The shunting-yard algorithm and checks for invalid expressions |
| `Command.h` | The interfaces for commands and their factory |
| `StackCommands` | The commands that calculate |
| `Stack.h`, `Array.h` | The data structures |
| `tests/test_calculator.cpp` | The tests |
