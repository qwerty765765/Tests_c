#ifndef ARRAY_H
#define ARRAY_H

#include <string>

class Array {
private:
    std::string* data;
    int capacity;
    int size;
    std::string name;

    void resize(int newCapacity);

public:
    Array(const std::string& name = "");
    ~Array();
    
    // Запрещаем копирование и присваивание
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    
    void pushBack(const std::string& value);
    void insert(int index, const std::string& value);
    std::string get(int index) const;
    void remove(int index);
    void replace(int index, const std::string& value);
    int length() const;
    void print() const;
    void cleanup();
    
    // Геттеры
    const std::string& getName() const { return name; }
    bool isEmpty() const { return size == 0; }
    const std::string* getData() const { return data; }
};

#endif
