#include "Calculator.h"
#include "ExpressionError.h"

#include <iostream>
#include <string>

namespace {

// Calculates one expression from the command line, for use in scripts
int calculateOnce(const std::string& expression) {
    try {
        std::cout << calculate(expression).value << "\n";
        return 0;
    } catch (const ExpressionError& error) {
        std::cerr << error.what() << "\n";
        return 1;
    }
}

void calculateUntilQuit() {
    std::cout << "Enter an expression, such as (2 + 3) * 4, or QUIT to stop.\n";
    std::string line;
    while (std::cout << "> " << std::flush && std::getline(std::cin, line)) {
        if (line == "QUIT" || line == "quit") {
            return;
        }
        try {
            const Result result = calculate(line);
            std::cout << "Postfix: " << result.postfix << "\n"
                      << "Result:  " << result.value << "\n\n";
        } catch (const ExpressionError& error) {
            std::cout << error.what() << "\n\n";
        }
    }
    std::cout << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [\"expression\"]\n";
        return 2;
    }
    if (argc == 2) {
        return calculateOnce(argv[1]);
    }
    calculateUntilQuit();
    return 0;
}
