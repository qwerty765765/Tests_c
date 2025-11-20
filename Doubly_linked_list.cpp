#include "Doubly_linked_list.h"
#include <iostream>

DoublyLinkedList::DoublyLinkedList(const std::string& name) 
    : head(nullptr), tail(nullptr), name(name) {}

DoublyLinkedList::~DoublyLinkedList() {
    cleanup();
}

void DoublyLinkedList::pushFront(const std::string& value) {
    DLLNode* newNode = new DLLNode(value, nullptr, head);
    if (head) {
        head->prev = newNode;
    }
    head = newNode;
    if (!tail) {
        tail = newNode;
    }
}

void DoublyLinkedList::pushBack(const std::string& value) {
    DLLNode* newNode = new DLLNode(value, tail, nullptr);
    if (tail) {
        tail->next = newNode;
    }
    tail = newNode;
    if (!head) {
        head = newNode;
    }
}

void DoublyLinkedList::insertBefore(const std::string& target, const std::string& value) {
    DLLNode* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    
    if (current) {
        DLLNode* newNode = new DLLNode(value, current->prev, current);
        if (current->prev) {
            current->prev->next = newNode;
        } else {
            head = newNode;
        }
        current->prev = newNode;
    }
}

void DoublyLinkedList::insertAfter(const std::string& target, const std::string& value) {
    DLLNode* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    
    if (current) {
        DLLNode* newNode = new DLLNode(value, current, current->next);
        if (current->next) {
            current->next->prev = newNode;
        } else {
            tail = newNode;
        }
        current->next = newNode;
    }
}

void DoublyLinkedList::deleteFront() {
    if (!head) return;
    
    DLLNode* temp = head;
    head = head->next;
    if (head) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    delete temp;
}

void DoublyLinkedList::deleteBack() {
    if (!tail) return;
    
    DLLNode* temp = tail;
    tail = tail->prev;
    if (tail) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    delete temp;
}

void DoublyLinkedList::deleteBefore(const std::string& target) {
    DLLNode* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    
    if (current && current->prev) {
        DLLNode* temp = current->prev;
        if (temp->prev) {
            temp->prev->next = current;
        } else {
            head = current;
        }
        current->prev = temp->prev;
        delete temp;
    }
}

void DoublyLinkedList::deleteAfter(const std::string& target) {
    DLLNode* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    
    if (current && current->next) {
        DLLNode* temp = current->next;
        current->next = temp->next;
        if (temp->next) {
            temp->next->prev = current;
        } else {
            tail = current;
        }
        delete temp;
    }
}

void DoublyLinkedList::deleteByValue(const std::string& value) {
    DLLNode* current = head;
    while (current) {
        if (current->data == value) {
            DLLNode* temp = current;
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                head = current->next;
            }
            if (current->next) {
                current->next->prev = current->prev;
            } else {
                tail = current->prev;
            }
            current = current->next;
            delete temp;
        } else {
            current = current->next;
        }
    }
}

DLLNode* DoublyLinkedList::findByValue(const std::string& value) const {
    DLLNode* current = head;
    while (current) {
        if (current->data == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void DoublyLinkedList::printForward() const {
    std::cout << "Doubly Linked List '" << name << "' (forward): ";
    DLLNode* current = head;
    while (current) {
        std::cout << current->data;
        if (current->next) {
            std::cout << " <-> ";
        }
        current = current->next;
    }
    std::cout << " -> NULL" << std::endl;
}

void DoublyLinkedList::printBackward() const {
    std::cout << "Doubly Linked List '" << name << "' (backward): ";
    DLLNode* current = tail;
    while (current) {
        std::cout << current->data;
        if (current->prev) {
            std::cout << " <-> ";
        }
        current = current->prev;
    }
    std::cout << " -> NULL" << std::endl;
}

void DoublyLinkedList::cleanup() {
    DLLNode* current = head;
    while (current) {
        DLLNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
}
