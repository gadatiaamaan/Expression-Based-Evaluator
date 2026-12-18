CXX ?= g++
CXXFLAGS ?= -O2
override CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion

OBJECTS = Calculator.o Converter.o StackCommands.o
HEADERS = $(wildcard *.h)

.PHONY: all run test sanitize leakcheck clean

all: calculator

calculator: main.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test_calculator: tests/test_calculator.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: calculator
	./calculator

test: test_calculator
	./test_calculator

# Runs the tests with checks for memory errors and undefined behavior
sanitize:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_calculator.cpp $(OBJECTS:.o=.cpp) -o test_sanitize
	./test_sanitize

# Needs Valgrind, which is available on Linux
leakcheck: test_calculator
	valgrind --leak-check=full --error-exitcode=1 ./test_calculator

clean:
	rm -f *.o tests/*.o calculator test_calculator test_sanitize
