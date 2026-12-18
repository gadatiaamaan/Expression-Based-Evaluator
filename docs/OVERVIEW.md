# Expression Evaluator at a Glance

**A calculator that reads a whole expression, follows the order of operations, and explains what's wrong when it can't give an answer. Built in C++17 from the data structures up.**

---

## In plain terms

Type `2 + 3 * 4` and a basic calculator that works left to right says 20. The right answer is 14, because multiplication comes first. Getting that right for any expression, with any number of parentheses, is a classic computer science problem, and compilers solve a version of it for every line of code.

This calculator:

- **Follows the rules of math:** order of operations, parentheses, and negative numbers.
- **Shows its work:** it prints the expression in the order it was calculated.
- **Explains mistakes:** a missing parenthesis or a division by zero gets a clear message, with the position of the problem where there is one.
- **Never guesses:** if an expression is incomplete or an answer is too large, it says so instead of showing a wrong number.

## For engineers

A **C++17** program with no dependencies, in two steps: the **shunting-yard algorithm** converts infix to postfix, and a list of **commands** calculates the result on a stack.

- **Design patterns with a purpose:** the converter creates commands through an abstract factory, so it doesn't depend on how they calculate. The tests swap in a second factory that writes text.
- **Data structures from scratch:** a growable array and a stack, with safe copying and moving, and automatic cleanup.
- **No recursion:** an expression with 100,000 nested parentheses works without running out of stack space.
- **Safe arithmetic:** overflow is undefined behavior in C++, so it's detected before it happens.
- **Tested:** over 10,000 checks, most of them random expressions generated together with their answers.

---

## A two-minute tour

Start it with `make run`, then try these:

| Enter | What it shows |
|---|---|
| `2 + 3 * 4` | Multiplication first: postfix `2 3 4 * +`, result 14 |
| `(2 + 3) * 4` | Parentheses change the order: `2 3 + 4 *`, result 20 |
| `10 - 4 - 3` | Equal operators go from left to right: 3, not 9 |
| `-(2 + 3) * 2` | Negative expressions: -10 |
| `3 * (1 + 2` | A missing parenthesis, and where it was opened |
| `1 / 0` | A message, not a crash |
| `9223372036854775807 + 1` | Overflow is caught |

---

## Questions and answers

**Why convert to postfix?**
In postfix, `(2 + 3) * 4` is written `2 3 + 4 *`. The order is already worked out, so there are no parentheses or precedence rules left, and a single pass with one stack gives the answer.

**What were the hardest problems?**
- **Telling the two minus signs apart.** In `2 - -3`, the first subtracts and the second makes a number negative. The converter tracks whether a number or an operator should come next, which settles it and also catches most invalid expressions.
- **Refusing to guess.** The first version gave an answer for incomplete expressions: `1 +` was 1, and a trailing space turned `2 + 3` into 6. Now an expression is either valid or explained.
- **Overflow at the edges.** The smallest whole number has no positive counterpart, so even negating it or dividing it by -1 overflows. These cases have their own checks and tests.

**Why rebuild it?**
The first version no longer compiled, and crashed on things like dividing by zero. The rebuild keeps its design and fixes how it was carried out.

**How is it tested?**
Known answers, invalid expressions with the exact message expected, the limits of 64-bit numbers, and 10,000 random expressions. The random ones only use parentheses where they're needed, so they test the order of operations.

**What are its limits?**
It works with whole numbers only, so `7 / 2` is 3. There are no variables or functions.

**What's next?**
Decimals, powers, and functions such as `max`.

---

## Key facts

| | |
|---|---|
| **Stack** | C++17 and Make, with no other dependencies |
| **Algorithms** | Shunting-yard conversion and postfix evaluation, both in linear time |
| **Design patterns** | Command, Abstract Factory |
| **Tests** | Over 10,000 checks: `make test` |
| **Setup** | One command: `make run` |

## Links

- **Source code:** [github.com/gadatiaamaan/Expression-Based-Evaluator](https://github.com/gadatiaamaan/Expression-Based-Evaluator)
- **Run it, and read about the design:** [README.md](../README.md)
