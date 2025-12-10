// Member 2 - Melvin Chen Wen Jian

#ifndef MEMBER2_ARRAY_HPP
#define MEMBER2_ARRAY_HPP

#include <cstddef>
#include <stdexcept>

template <typename T>
class Member2Array {
private:
    T* data;
    std::size_t capacity;
    std::size_t length;

    void resize(std::size_t newCapacity) {
        T* newData = new T[newCapacity];
        for (std::size_t i = 0; i < length; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Default constructor
    explicit Member2Array(std::size_t initialCapacity = 8)
        : data(new T[initialCapacity]), capacity(initialCapacity), length(0) {}

    // Deep copy constructor
    Member2Array(const Member2Array& other)
        : data(new T[other.capacity]), capacity(other.capacity), length(other.length) {
        for (std::size_t i = 0; i < length; ++i)
            data[i] = other.data[i];
    }

    // Deep copy assignment operator
    Member2Array& operator=(const Member2Array& other) {
        if (this != &other) {
            delete[] data; // free the old memory used
            capacity = other.capacity;
            length = other.length;
            data = new T[capacity];
            for (std::size_t i = 0; i < length; ++i)
                data[i] = other.data[i];
        }
        return *this;
    }

    // Destructor
    ~Member2Array() { delete[] data; }

    // Add element to array
    void add(const T& item) {
        if (length >= capacity)
            resize(capacity * 2);
        data[length++] = item;
    }

    std::size_t size() const { return length; }

    T& operator[](std::size_t index) {
        if (index >= length)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    const T& operator[](std::size_t index) const {
        if (index >= length)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    void clear() { length = 0; }

    // iterator support
    T* begin() { return data; }
    T* end() { return data + length; }
    const T* begin() const { return data; }
    const T* end() const { return data + length; }
};

#endif // MEMBER2_ARRAY_HPP