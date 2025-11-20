#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>
#include <vector>

class HashEntry {
private:
    std::string key;
    std::string value;
    HashEntry* next;

public:
    HashEntry(const std::string& k, const std::string& v, HashEntry* nextNode = nullptr)
        : key(k), value(v), next(nextNode) {}
    
    // Геттеры
    std::string getKey() const { return key; }
    std::string getValue() const { return value; }
    HashEntry* getNext() const { return next; }
    
    friend class HashTable;
};

class HashTable {
private:
    std::vector<HashEntry*> buckets;
    int capacity;
    int size;
    std::string name;

    void resize(int newCapacity);
    unsigned int hashFunction(const std::string& key) const;
    unsigned int hashFunctionWithCapacity(const std::string& key, int cap) const; // ДОБАВИТЬ ОБЪЯВЛЕНИЕ

public:
    HashTable(const std::string& name = "");
    ~HashTable();
    
    // Запрещаем копирование и присваивание
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    
    void insert(const std::string& key, const std::string& value);
    bool search(const std::string& key, std::string& value) const;
    bool remove(const std::string& key);
    void print() const;
    void cleanup();
    int getSize() const;
    bool isEmpty() const;
    
    // Геттеры
    const std::string& getName() const { return name; }
    int getCapacity() const { return capacity; }
    const std::vector<HashEntry*>& getBuckets() const { return buckets; }
};

#endif
