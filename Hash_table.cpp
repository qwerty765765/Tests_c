#include "Hash_table.h"
#include <iostream>
#include <string>

HashTable::HashTable(const std::string& name) 
    : capacity(10), size(0), name(name) {
    buckets.resize(capacity, nullptr);
}

HashTable::~HashTable() {
    cleanup();
}

// Добавляем вспомогательный метод для ресайза
unsigned int HashTable::hashFunctionWithCapacity(const std::string& key, int cap) const {
    unsigned int hash = 5381;
    for (char c : key) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % cap;
}

unsigned int HashTable::hashFunction(const std::string& key) const {
    return hashFunctionWithCapacity(key, capacity);
}

void HashTable::resize(int newCapacity) {
    std::vector<HashEntry*> newBuckets(newCapacity, nullptr);
    
    int oldCapacity = capacity;
    
    // Перехеширование всех элементов с новой capacity
    for (int i = 0; i < oldCapacity; ++i) {
        HashEntry* current = buckets[i];
        while (current) {
            HashEntry* next = current->next;
            
            // Используем вспомогательный метод для вычисления хеша
            unsigned int newIndex = hashFunctionWithCapacity(current->key, newCapacity);
            
            // Вставка в новую таблицу
            current->next = newBuckets[newIndex];
            newBuckets[newIndex] = current;
            
            current = next;
        }
    }
    
    buckets = newBuckets;
    capacity = newCapacity;
}

void HashTable::insert(const std::string& key, const std::string& value) {
    if (size >= capacity * 0.7) {
        resize(capacity * 2);
    }
    
    unsigned int index = hashFunction(key);
    
    HashEntry* current = buckets[index];
    while (current) {
        if (current->key == key) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    HashEntry* newEntry = new HashEntry(key, value, buckets[index]);
    buckets[index] = newEntry;
    size++;
}

bool HashTable::search(const std::string& key, std::string& value) const {
    unsigned int index = hashFunction(key);
    HashEntry* current = buckets[index];
    
    while (current) {
        if (current->key == key) {
            value = current->value;
            return true;
        }
        current = current->next;
    }
    
    return false;
}

bool HashTable::remove(const std::string& key) {
    unsigned int index = hashFunction(key);
    HashEntry* current = buckets[index];
    HashEntry* prev = nullptr;
    
    while (current) {
        if (current->key == key) {
            if (prev) {
                prev->next = current->next;
            } else {
                buckets[index] = current->next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    
    return false;
}

void HashTable::print() const {
    std::cout << "Хеш-таблица '" << name << "':" << std::endl;
    for (int i = 0; i < capacity; ++i) {
        std::cout << "  [" << i << "]: ";
        HashEntry* current = buckets[i];
        if (!current) {
            std::cout << "NULL";
        } else {
            while (current) {
                std::cout << "{" << current->key << ": " << current->value << "}";
                if (current->next) {
                    std::cout << " -> ";
                }
                current = current->next;
            }
        }
        std::cout << std::endl;
    }
}

void HashTable::cleanup() {
    for (int i = 0; i < capacity; ++i) {
        HashEntry* current = buckets[i];
        while (current) {
            HashEntry* temp = current;
            current = current->next;
            delete temp;
        }
        buckets[i] = nullptr;
    }
    size = 0;
}

int HashTable::getSize() const {
    return size;
}

bool HashTable::isEmpty() const {
    return size == 0;
}
