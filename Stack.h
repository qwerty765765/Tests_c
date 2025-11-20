#ifndef STACK_H
#define STACK_H

#include <string>

class StackNode {
private:
    std::string data;
    StackNode* next;

public:
    StackNode(const std::string& value, StackNode* nextNode = nullptr)
        : data(value), next(nextNode) {}
    
    // Геттеры
    std::string getData() const { return data; }
    StackNode* getNext() const { return next; }
    
    friend class Stack;
};

class Stack {
private:
    StackNode* top;
    int size;
    std::string name;

public:
    Stack(const std::string& name = "");
    ~Stack();
    
    // Запрещаем копирование и присваивание
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    
    void push(const std::string& value);
    std::string pop();
    std::string peek() const;
    bool isEmpty() const;
    void print() const;
    void cleanup();
    
    // Геттеры
    const std::string& getName() const { return name; }
    int getSize() const { return size; }
    StackNode* getTop() const { return top; }
};

#endif
