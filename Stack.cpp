#include "Stack.h"
#include <iostream>
#include <stdexcept>

Stack::Stack(const std::string& name) : top(nullptr), size(0), name(name) {}

Stack::~Stack() {
    cleanup();
}

void Stack::push(const std::string& value) {
    StackNode* newNode = new StackNode(value, top);
    top = newNode;
    size++;
}

std::string Stack::pop() {
    if (isEmpty()) {
        throw std::runtime_error("Стек пуст");
    }
    
    StackNode* temp = top;
    std::string value = temp->data;
    top = top->next;
    delete temp;
    size--;
    return value;
}

std::string Stack::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Стек пуст");
    }
    return top->data;
}

bool Stack::isEmpty() const {
    return top == nullptr;
}

void Stack::print() const {
    std::cout << "Стек '" << name << "': [";
    StackNode* current = top;
    bool first = true;
    while (current) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << current->data;
        current = current->next;
        first = false;
    }
    std::cout << "]" << std::endl;
}

void Stack::cleanup() {
    while (!isEmpty()) {
        pop();
    }
}
