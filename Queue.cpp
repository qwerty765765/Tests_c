#include "Queue.h"
#include <iostream>
#include <stdexcept>

Queue::Queue(const std::string& name) 
    : front(nullptr), rear(nullptr), size(0), name(name) {}

Queue::~Queue() {
    cleanup();
}

void Queue::push(const std::string& value) {
    QueueNode* newNode = new QueueNode(value, nullptr);
    if (isEmpty()) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

std::string Queue::pop() {
    if (isEmpty()) {
        throw std::runtime_error("Очередь пуста");
    }
    
    QueueNode* temp = front;
    std::string value = temp->data;
    front = front->next;
    if (front == nullptr) {
        rear = nullptr;
    }
    delete temp;
    size--;
    return value;
}

std::string Queue::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Очередь пуста");
    }
    return front->data;
}

bool Queue::isEmpty() const {
    return front == nullptr;
}

void Queue::print() const {
    std::cout << "Очередь '" << name << "': [";
    QueueNode* current = front;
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

void Queue::cleanup() {
    while (!isEmpty()) {
        pop();
    }
}
