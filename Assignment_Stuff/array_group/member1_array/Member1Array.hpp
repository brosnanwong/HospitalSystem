//member 1 aka qicai's header file for custom array

#ifndef MEMBER1_ARRAY_HPP
#define MEMBER1_ARRAY_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <atomic>
#include <iostream>

// -------------------- MemoryTracker (non-template) --------------------
struct MemoryTracker {
    static void add_bytes(std::size_t n) {
        g_bytes.fetch_add(n, std::memory_order_relaxed);
    }
    static void remove_bytes(std::size_t n) {
        g_bytes.fetch_sub(n, std::memory_order_relaxed);
    }
    static std::size_t get_bytes() {
        return g_bytes.load(std::memory_order_relaxed);
    }
    static double get_megabytes() {
        return static_cast<double>(get_bytes()) / (1024.0 * 1024.0);
    }
    
    static std::atomic<std::size_t> g_bytes;
};

// -------------------- Member1Array<T> --------------------
template<typename T>
class Member1Array {
public:
    using size_type = std::size_t;

    Member1Array() noexcept : m_data(nullptr), m_size(0), m_capacity(0) {}

    //destructor
    ~Member1Array() {
        if (m_data) {
            MemoryTracker::remove_bytes(sizeof(T) * m_capacity);
            delete[] m_data;
            m_data = nullptr;
        }
    }

    //copy constructor
    Member1Array(const Member1Array& other)
        : m_data(nullptr), m_size(0), m_capacity(0) {
        if (other.m_size > 0) {
            m_data = new T[other.m_capacity];
            MemoryTracker::add_bytes(sizeof(T) * other.m_capacity);
            for (size_type i = 0; i < other.m_size; ++i) {
                m_data[i] = other.m_data[i];
            }
            m_size = other.m_size;
            m_capacity = other.m_capacity;
        }
    }

    //copy assignment operator
    Member1Array& operator=(const Member1Array& other) {
        if (this != &other) {
            Member1Array temp(other);
            swap(temp);
        }
        return *this;
    }

    //move constructor
    Member1Array(Member1Array&& other) noexcept
        : m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity) {
        other.m_data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }

    //move assignment operator
    Member1Array& operator=(Member1Array&& other) noexcept {
        if (this != &other) {
            if (m_data) {
                MemoryTracker::remove_bytes(sizeof(T) * m_capacity);
                delete[] m_data;
            }
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.m_data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this;
    }

    //add funnction
    void add(const T& item) {
        ensure_capacity_for_one_more();
        m_data[m_size++] = item;
    }

    void add(T&& item) {
        ensure_capacity_for_one_more();
        m_data[m_size++] = std::move(item);
    }

    void pop_back() {
        if (m_size == 0) throw std::out_of_range("pop_back() on empty array");
        --m_size;
    }

    void clear() noexcept {
        m_size = 0;
    }

    T& operator[](size_type index) {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        return m_data[index];
    }

    const T& operator[](size_type index) const {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        return m_data[index];
    }

    T* data() noexcept { return m_data; }
    const T* data() const noexcept { return m_data; }

    size_type size() const noexcept { return m_size; }
    size_type capacity() const noexcept { return m_capacity; }

    //reserve function
    void reserve(size_type new_capacity) {
        if (new_capacity <= m_capacity) return;

        T* new_data = new T[new_capacity];
        MemoryTracker::add_bytes(sizeof(T) * new_capacity);

        for (size_type i = 0; i < m_size; ++i) {
            new_data[i] = std::move(m_data[i]);
        }

        if (m_data) {
            MemoryTracker::remove_bytes(sizeof(T) * m_capacity);
            delete[] m_data;
        }
        m_data = new_data;
        m_capacity = new_capacity;
    }

    void swap(Member1Array& other) noexcept {
        std::swap(m_data, other.m_data);
        std::swap(m_size, other.m_size);
        std::swap(m_capacity, other.m_capacity);
    }

    static std::size_t tracked_bytes() {
        return MemoryTracker::get_bytes();
    }
    static double tracked_megabytes() {
        return MemoryTracker::get_megabytes();
    }

private:
    T* m_data;
    size_type m_size;
    size_type m_capacity;

    //helper function
    void ensure_capacity_for_one_more() {
        if (m_size < m_capacity) return;
        reserve(m_capacity == 0 ? 1 : m_capacity * 2);
    }
};

template<typename T>
inline void swap(Member1Array<T>& a, Member1Array<T>& b) noexcept {
    a.swap(b);
}

#endif // MEMBER1_ARRAY_HPP