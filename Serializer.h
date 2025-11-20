#ifndef SERIALIZER_H
#define SERIALIZER_H

#include "Database.h"
#include <string>
#include <fstream>
#include <vector>

enum class SerializationFormat {
    TEXT,
    BINARY
};

class Serializer {
public:
    // Сериализация всей базы данных
    static bool serializeDatabase(const Database* db, const std::string& filename, SerializationFormat format);
    static bool deserializeDatabase(Database* db, const std::string& filename, SerializationFormat format);
    
    // Сериализация отдельных структур
    static bool serializeArray(const Array* arr, std::ostream& os, SerializationFormat format);
    static bool deserializeArray(Array* arr, std::istream& is, SerializationFormat format);
    
    static bool serializeSLL(const SinglyLinkedList* sll, std::ostream& os, SerializationFormat format);
    static bool deserializeSLL(SinglyLinkedList* sll, std::istream& is, SerializationFormat format);
    
    static bool serializeDLL(const DoublyLinkedList* dll, std::ostream& os, SerializationFormat format);
    static bool deserializeDLL(DoublyLinkedList* dll, std::istream& is, SerializationFormat format);
    
    static bool serializeStack(const Stack* stack, std::ostream& os, SerializationFormat format);
    static bool deserializeStack(Stack* stack, std::istream& is, SerializationFormat format);
    
    static bool serializeQueue(const Queue* queue, std::ostream& os, SerializationFormat format);
    static bool deserializeQueue(Queue* queue, std::istream& is, SerializationFormat format);
    
    static bool serializeTree(const AVLTree* tree, std::ostream& os, SerializationFormat format);
    static bool deserializeTree(AVLTree* tree, std::istream& is, SerializationFormat format);
    
    static bool serializeHashTable(const HashTable* table, std::ostream& os, SerializationFormat format);
    static bool deserializeHashTable(HashTable* table, std::istream& is, SerializationFormat format);

private:
    // Вспомогательные методы для бинарной сериализации
    static void writeStringBinary(const std::string& str, std::ostream& os);
    static std::string readStringBinary(std::istream& is);
    static void writeIntBinary(int value, std::ostream& os);
    static int readIntBinary(std::istream& is);
};

#endif
