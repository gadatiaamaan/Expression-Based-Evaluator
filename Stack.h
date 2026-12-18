#ifndef STACK_H
#define STACK_H

#include "Array.h"

// A last-in, first-out stack built on Array. Reading from an empty stack
// throws std::out_of_range.
template <typename T>
class Stack {
public:
    void push(T value) { values_.add(std::move(value)); }
    T pop() { return values_.removeLast(); }
    const T& top() const { return values_[values_.size() - 1]; }

    bool isEmpty() const { return values_.isEmpty(); }
    std::size_t size() const { return values_.size(); }

private:
    Array<T> values_;
};

#endif
