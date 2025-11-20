#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <string>

class SLLNode {
private:
    std::string data;
    SLLNode* next;

public:
    SLLNode(const std::string& value, SLLNode* nextNode = nullptr) 
        : data(value), next(nextNode) {}
    
    // Геттеры
    std::string getData() const { return data; }
    SLLNode* getNext() const { return next; }
    
    friend class SinglyLinkedList;
};

class SinglyLinkedList {
private:
    SLLNode* head;
    SLLNode* tail;
    std::string name;

    void printReverseHelper(SLLNode* node) const;

public:
    SinglyLinkedList(const std::string& name = "");
    ~SinglyLinkedList();
    
    // Запрещаем копирование и присваивание
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;
    
    void pushFront(const std::string& value);
    void pushBack(const std::string& value);
    void insertBefore(const std::string& target, const std::string& value);
    void insertAfter(const std::string& target, const std::string& value);
    void deleteFront();
    void deleteBack();
    void deleteBefore(const std::string& target);
    void deleteAfter(const std::string& target);
    void deleteByValue(const std::string& value);
    SLLNode* findByValue(const std::string& value) const;
    void print() const;
    void printReverse() const;
    void cleanup();
    
    // Геттеры
    const std::string& getName() const { return name; }
    bool isEmpty() const { return head == nullptr; }
    SLLNode* getHead() const { return head; }
    SLLNode* getTail() const { return tail; }
};

#endif
