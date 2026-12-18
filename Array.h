#ifndef ARRAY_H
#define ARRAY_H

#include <algorithm>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

// A growable array, written from scratch for this project.
//
// It owns its elements, so copying an array copies every element. It also holds
// types that can only be moved, such as std::unique_ptr.
template <typename T>
class Array {
public:
    Array() = default;

    Array(const Array& other)
        : data_(std::make_unique<T[]>(other.size_)), size_(other.size_), capacity_(other.size_) {
        std::copy(other.begin(), other.end(), data_.get());
    }

    Array(Array&& other) noexcept
        : data_(std::move(other.data_)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {}

    // Takes a copy and swaps with it. This covers both copying and moving, and
    // leaves the array unchanged if making the copy fails.
    Array& operator=(Array other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        return *this;
    }

    std::size_t size() const { return size_; }
    bool isEmpty() const { return size_ == 0; }

    T& operator[](std::size_t index) {
        requireIndex(index);
        return data_[index];
    }

    const T& operator[](std::size_t index) const {
        requireIndex(index);
        return data_[index];
    }

    void add(T value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_++] = std::move(value);
    }

    // Removes the last element and returns it
    T removeLast() {
        requireIndex(size_ - 1);  // When empty, this wraps to a huge index
        return std::exchange(data_[--size_], T());
    }

    // These let a range-based for loop go through the array
    T* begin() { return data_.get(); }
    T* end() { return data_.get() + size_; }
    const T* begin() const { return data_.get(); }
    const T* end() const { return data_.get() + size_; }

private:
    void requireIndex(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("That position is outside the array");
        }
    }

    // Doubling means that adding n elements takes O(n) steps in total
    void grow() {
        const std::size_t capacity = capacity_ == 0 ? 8 : capacity_ * 2;
        auto data = std::make_unique<T[]>(capacity);
        std::move(begin(), end(), data.get());
        data_ = std::move(data);
        capacity_ = capacity;
    }

    std::unique_ptr<T[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};

#endif
