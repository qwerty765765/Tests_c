#include "Singly_linked_list.h"
#include <iostream>
#include <stdexcept>

SinglyLinkedList::SinglyLinkedList(const std::string& name) 
    : head(nullptr), tail(nullptr), name(name) {}

SinglyLinkedList::~SinglyLinkedList() {
    cleanup();
}

void SinglyLinkedList::pushFront(const std::string& value) {
    SLLNode* newNode = new SLLNode(value, head);
    head = newNode;
    if (!tail) {
        tail = newNode;
    }
}

void SinglyLinkedList::pushBack(const std::string& value) {
    SLLNode* newNode = new SLLNode(value, nullptr);
    if (!head) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

void SinglyLinkedList::insertBefore(const std::string& target, const std::string& value) {
    if (!head) return;
    
    if (head->data == target) {
        pushFront(value);
        return;
    }
    
    SLLNode* current = head;
    while (current->next && current->next->data != target) {
        current = current->next;
    }
    
    if (current->next) {
        SLLNode* newNode = new SLLNode(value, current->next);
        current->next = newNode;
    }
}

void SinglyLinkedList::insertAfter(const std::string& target, const std::string& value) {
    SLLNode* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    
    if (current) {
        SLLNode* newNode = new SLLNode(value, current->next);
        current->next = newNode;
        if (current == tail) {
            tail = newNode;
        }
    }
}

void SinglyLinkedList::deleteFront() {
    if (!head) return;
    
    SLLNode* temp = head;
    head = head->next;
    if (!head) {
        tail = nullptr;
    }
    delete temp;
}

void SinglyLinkedList::deleteBack() {
    if (!head) return;
    
    if (!head->next) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }
    
    SLLNode* current = head;
    while (current->next != tail) {
        current = current->next;
    }
    
    delete tail;
    tail = current;
    tail->next = nullptr;
}

void SinglyLinkedList::deleteBefore(const std::string& target) {
    if (!head || !head->next) return;
    
    if (head->next->data == target) {
        deleteFront();
        return;
    }
    
    SLLNode* current = head;
    while (current->next && current->next->next && current->next->next->data != target) {
        current = current->next;
    }
    
    if (current->next && current->next->next && current->next->next->data == target) {
        SLLNode* temp = current->next;
        current->next = current->next->next;
        delete temp;
    }
}

void SinglyLinkedList::deleteAfter(const std::string& target) {
    SLLNode* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    
    if (current && current->next) {
        SLLNode* temp = current->next;
        current->next = current->next->next;
        if (temp == tail) {
            tail = current;
        }
        delete temp;
    }
}

void SinglyLinkedList::deleteByValue(const std::string& value) {
    while (head && head->data == value) {
        deleteFront();
    }
    
    if (!head) return;
    
    SLLNode* current = head;
    while (current->next) {
        if (current->next->data == value) {
            SLLNode* temp = current->next;
            current->next = current->next->next;
            if (temp == tail) {
                tail = current;
            }
            delete temp;
        } else {
            current = current->next;
        }
    }
}

SLLNode* SinglyLinkedList::findByValue(const std::string& value) const {
    SLLNode* current = head;
    while (current) {
        if (current->data == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void SinglyLinkedList::print() const {
    std::cout << "Односвязный список '" << name << "': ";
    SLLNode* current = head;
    while (current) {
        std::cout << current->data;
        if (current->next) {
            std::cout << " -> ";
        }
        current = current->next;
    }
    std::cout << " -> NULL" << std::endl;
}

void SinglyLinkedList::printReverseHelper(SLLNode* node) const {
    if (!node) return;
    printReverseHelper(node->next);
    std::cout << node->data;
    if (node->next) {
        std::cout << " <- ";
    }
}

void SinglyLinkedList::printReverse() const {
    std::cout << "Односвязный список '" << name << "' (обратный): ";
    printReverseHelper(head);
    std::cout << " <- NULL" << std::endl;
}

void SinglyLinkedList::cleanup() {
    SLLNode* current = head;
    while (current) {
        SLLNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
}
