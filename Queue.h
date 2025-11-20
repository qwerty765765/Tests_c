#ifndef QUEUE_H
#define QUEUE_H

#include <string>

class QueueNode {
private:
    std::string data;
    QueueNode* next;

public:
    QueueNode(const std::string& value, QueueNode* nextNode = nullptr)
        : data(value), next(nextNode) {}
    
    // Геттеры
    std::string getData() const { return data; }
    QueueNode* getNext() const { return next; }
    
    friend class Queue;
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;
    std::string name;

public:
    Queue(const std::string& name = "");
    ~Queue();
    
    // Запрещаем копирование и присваивание
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    
    void push(const std::string& value);
    std::string pop();
    std::string peek() const;
    bool isEmpty() const;
    void print() const;
    void cleanup();
    
    // Геттеры
    const std::string& getName() const { return name; }
    int getSize() const { return size; }
    QueueNode* getFront() const { return front; }
    QueueNode* getRear() const { return rear; }
};

#endif
