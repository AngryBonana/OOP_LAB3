#ifndef ARRAY_H
#define ARRAY_H

#include "Figure.h"


class Array {
public:
    Array() = default;

    

    void push_back(Figure* fig) {
        if (size == capacity) {
            reserve(capacity == 0 ? 1 : capacity * 2);
        }
        data[size++] = fig;
    }

    void remove(size_t index) {
        if (index >= size) throw std::out_of_range("Index out of range");
        delete data[index];
        std::move(data + index + 1, data + size, data + index);
        --size;
    }

    Figure* operator[](size_t index) {
        return data[index];
    }

    const Figure* operator[](size_t index) const {
        return data[index];
    }

    size_t get_size() const {
        return size;
    }

    bool empty() const {
        return size == 0;
    }

    void clear() {
        for (size_t i = 0; i < size; ++i) {
            delete data[i];
        }
        delete[] data;
        data = nullptr;
        size = capacity = 0;
    }

    ~Array() {
        clear();
    }

private:
    void reserve(size_t new_cap) {
        Figure** new_data = new Figure*[new_cap];
        std::copy(data, data + size, new_data);
        delete[] data;
        data = new_data;
        capacity = new_cap;
    }

    Figure** data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
};

#endif