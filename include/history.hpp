#ifndef HISTORY_HPP
#define HISTORY_HPP
#include <limits>
#include <memory>
#include <utility>
#include "exceptions.hpp"

template <typename T>
class History {
private:
    T* data;
    int count;
    int capacity;

    void grow() {
        if (capacity > std::numeric_limits<int>::max() / 2) {
            throw LudoException("History capacity limit reached");
        }

        const int newCapacity = capacity * 2;
        std::unique_ptr<T[]> expanded(new T[newCapacity]);
        for (int i = 0; i < count; ++i) {
            expanded[i] = data[i];
        }

        delete[] data;
        data = expanded.release();
        capacity = newCapacity;
    }

    void swap(History& other) noexcept {
        using std::swap;
        swap(data, other.data);
        swap(count, other.count);
        swap(capacity, other.capacity);
    }

public:
    explicit History(int initialCapacity = 8)
        : data(nullptr), count(0), capacity(initialCapacity) {
        if (initialCapacity <= 0) {
            throw InvalidInputException("History capacity must be positive");
        }
        data = new T[capacity];
    }

    History(const History& other)
        : data(nullptr), count(other.count), capacity(other.capacity) {
        std::unique_ptr<T[]> copied(new T[capacity]);
        for (int i = 0; i < count; ++i) {
            copied[i] = other.data[i];
        }
        data = copied.release();
    }

    History& operator=(const History& other) {
        if (this != &other) {
            History copy(other);
            swap(copy);
        }
        return *this;
    }

    ~History() {
        delete[] data;
    }

    void push(const T& item) {
        T copy(item);
        if (count == capacity) {
            grow();
        }
        data[count] = copy;
        ++count;
    }

    T pop() {
        if (empty()) {
            throw LudoException("Cannot pop from an empty History");
        }
        T item(data[count - 1]);
        --count;
        return item;
    }

    T& operator[](int index) {
        if (index < 0 || index >= count) {
            throw LudoException("History index is out of range");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count) {
            throw LudoException("History index is out of range");
        }
        return data[index];
    }

    T& last() {
        if (empty()) {
            throw LudoException("Cannot access the last item of an empty History");
        }
        return data[count - 1];
    }

    const T& last() const {
        if (empty()) {
            throw LudoException("Cannot access the last item of an empty History");
        }
        return data[count - 1];
    }

    int size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    void clear() {
        count = 0;
    }
};

#endif
