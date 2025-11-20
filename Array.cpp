#include "Array.h"
#include <iostream>
#include <stdexcept>
#include <cstring>

Array::Array(const std::string& name) : capacity(10), size(0), name(name) {
    data = new std::string[capacity];
}

Array::~Array() {
    if (data) {
        delete[] data;
    }
}

void Array::resize(int newCapacity) {
    std::string* newData = new std::string[newCapacity];
    for (int i = 0; i < size; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void Array::pushBack(const std::string& value) {
    if (size >= capacity) {
        resize(capacity * 2);
    }
    data[size] = value;
    size++;
}

void Array::insert(int index, const std::string& value) {
    if (index < 0 || index > size) {
        throw std::out_of_range("Индекс вне диапазона");
    }
    if (size >= capacity) {
        resize(capacity * 2);
    }
    for (int i = size; i > index; --i) {
        data[i] = data[i - 1];
    }
    data[index] = value;
    size++;
}

std::string Array::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Индекс вне диапазона");
    }
    return data[index];
}

void Array::remove(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Индекс вне диапазона");
    }
    for (int i = index; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    size--;
}

void Array::replace(int index, const std::string& value) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Индекс вне диапазона");
    }
    data[index] = value;
}

int Array::length() const {
    return size;
}

void Array::print() const {
    std::cout << "Массив '" << name << "': [";
    for (int i = 0; i < size; ++i) {
        std::cout << data[i];
        if (i < size - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]" << std::endl;
}

void Array::cleanup() {
    // Вместо удаления данных, просто сбрасываем размер
    // Это безопаснее и позволяет повторно использовать массив
    size = 0;
}


