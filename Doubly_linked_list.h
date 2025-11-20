#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <string>

class DLLNode {
private:
    std::string data;
    DLLNode* prev;
    DLLNode* next;

public:
    DLLNode(const std::string& value, DLLNode* prevNode = nullptr, DLLNode* nextNode = nullptr)
        : data(value), prev(prevNode), next(nextNode) {}
    
    // Геттеры
    std::string getData() const { return data; }
    DLLNode* getNext() const { return next; }
    DLLNode* getPrev() const { return prev; }
    
    friend class DoublyLinkedList;
};

class DoublyLinkedList {
private:
    DLLNode* head;
    DLLNode* tail;
    std::string name;

public:
    DoublyLinkedList(const std::string& name = "");
    ~DoublyLinkedList();
    
    // Запрещаем копирование и присваивание
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;
    
    void pushFront(const std::string& value);
    void pushBack(const std::string& value);
    void insertBefore(const std::string& target, const std::string& value);
    void insertAfter(const std::string& target, const std::string& value);
    void deleteFront();
    void deleteBack();
    void deleteBefore(const std::string& target);
    void deleteAfter(const std::string& target);
    void deleteByValue(const std::string& value);
    DLLNode* findByValue(const std::string& value) const;
    void printForward() const;
    void printBackward() const;
    void cleanup();
    
    // Геттеры
    const std::string& getName() const { return name; }
    bool isEmpty() const { return head == nullptr; }
    DLLNode* getHead() const { return head; }
    DLLNode* getTail() const { return tail; }
};

#endif
