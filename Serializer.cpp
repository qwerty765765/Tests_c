#include "Serializer.h"
#include <iostream>
#include <sstream>

// Вспомогательные методы для бинарной сериализации
void Serializer::writeStringBinary(const std::string& str, std::ostream& os) {
    size_t length = str.length();
    os.write(reinterpret_cast<const char*>(&length), sizeof(length));
    os.write(str.c_str(), length);
}

std::string Serializer::readStringBinary(std::istream& is) {
    size_t length;
    is.read(reinterpret_cast<char*>(&length), sizeof(length));
    std::string str(length, ' ');
    is.read(&str[0], length);
    return str;
}

void Serializer::writeIntBinary(int value, std::ostream& os) {
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

int Serializer::readIntBinary(std::istream& is) {
    int value;
    is.read(reinterpret_cast<char*>(&value), sizeof(value));
    return value;
}

// Сериализация массива
bool Serializer::serializeArray(const Array* arr, std::ostream& os, SerializationFormat format) {
    if (!arr) return false;
    
    if (format == SerializationFormat::TEXT) {
        os << "ARRAY " << arr->getName() << " " << arr->length();
        for (int i = 0; i < arr->length(); i++) {
            os << " " << arr->get(i);
        }
        os << "\n";
    } else {
        // Бинарный формат
        writeStringBinary("ARRAY", os);
        writeStringBinary(arr->getName(), os);
        writeIntBinary(arr->length(), os);
        for (int i = 0; i < arr->length(); i++) {
            writeStringBinary(arr->get(i), os);
        }
    }
    return true;
}

bool Serializer::deserializeArray(Array* arr, std::istream& is, SerializationFormat format) {
    if (!arr) return false;
    
    arr->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "ARRAY") return false;
        
        // Имя уже установлено в конструкторе, данные загружаем
        for (int i = 0; i < size; i++) {
            std::string value;
            iss >> value;
            arr->pushBack(value);
        }
    } else {
        // Бинарный формат
        std::string type = readStringBinary(is);
        if (type != "ARRAY") return false;
        
        std::string name = readStringBinary(is);
        // Имя уже установлено в конструкторе, данные загружаем
        
        int size = readIntBinary(is);
        
        for (int i = 0; i < size; i++) {
            std::string value = readStringBinary(is);
            arr->pushBack(value);
        }
    }
    return true;
}

// Сериализация односвязного списка
bool Serializer::serializeSLL(const SinglyLinkedList* sll, std::ostream& os, SerializationFormat format) {
    if (!sll) return false;
    
    // Подсчет элементов
    int count = 0;
    SLLNode* current = sll->getHead();
    while (current) {
        count++;
        current = current->getNext();
    }
    
    if (format == SerializationFormat::TEXT) {
        os << "SLL " << sll->getName() << " " << count;
        current = sll->getHead();
        while (current) {
            os << " " << current->getData();
            current = current->getNext();
        }
        os << "\n";
    } else {
        writeStringBinary("SLL", os);
        writeStringBinary(sll->getName(), os);
        writeIntBinary(count, os);
        
        current = sll->getHead();
        while (current) {
            writeStringBinary(current->getData(), os);
            current = current->getNext();
        }
    }
    return true;
}

bool Serializer::deserializeSLL(SinglyLinkedList* sll, std::istream& is, SerializationFormat format) {
    if (!sll) return false;
    
    sll->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "SLL") return false;
        
        for (int i = 0; i < size; i++) {
            std::string value;
            iss >> value;
            sll->pushBack(value);
        }
    } else {
        std::string type = readStringBinary(is);
        if (type != "SLL") return false;
        
        std::string name = readStringBinary(is);
        int size = readIntBinary(is);
        
        for (int i = 0; i < size; i++) {
            std::string value = readStringBinary(is);
            sll->pushBack(value);
        }
    }
    return true;
}

// Сериализация двусвязного списка
bool Serializer::serializeDLL(const DoublyLinkedList* dll, std::ostream& os, SerializationFormat format) {
    if (!dll) return false;
    
    int count = 0;
    DLLNode* current = dll->getHead();
    while (current) {
        count++;
        current = current->getNext();
    }
    
    if (format == SerializationFormat::TEXT) {
        os << "DLL " << dll->getName() << " " << count;
        current = dll->getHead();
        while (current) {
            os << " " << current->getData();
            current = current->getNext();
        }
        os << "\n";
    } else {
        writeStringBinary("DLL", os);
        writeStringBinary(dll->getName(), os);
        writeIntBinary(count, os);
        
        current = dll->getHead();
        while (current) {
            writeStringBinary(current->getData(), os);
            current = current->getNext();
        }
    }
    return true;
}

bool Serializer::deserializeDLL(DoublyLinkedList* dll, std::istream& is, SerializationFormat format) {
    if (!dll) return false;
    
    dll->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "DLL") return false;
        
        for (int i = 0; i < size; i++) {
            std::string value;
            iss >> value;
            dll->pushBack(value);
        }
    } else {
        std::string type = readStringBinary(is);
        if (type != "DLL") return false;
        
        std::string name = readStringBinary(is);
        int size = readIntBinary(is);
        
        for (int i = 0; i < size; i++) {
            std::string value = readStringBinary(is);
            dll->pushBack(value);
        }
    }
    return true;
}

// Сериализация стека
bool Serializer::serializeStack(const Stack* stack, std::ostream& os, SerializationFormat format) {
    if (!stack) return false;
    
    // Для стека сохраняем в обратном порядке
    std::vector<std::string> temp;
    StackNode* current = stack->getTop();
    while (current) {
        temp.push_back(current->getData());
        current = current->getNext();
    }
    
    if (format == SerializationFormat::TEXT) {
        os << "STACK " << stack->getName() << " " << temp.size();
        for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
            os << " " << *it;
        }
        os << "\n";
    } else {
        writeStringBinary("STACK", os);
        writeStringBinary(stack->getName(), os);
        writeIntBinary(temp.size(), os);
        
        for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
            writeStringBinary(*it, os);
        }
    }
    return true;
}

bool Serializer::deserializeStack(Stack* stack, std::istream& is, SerializationFormat format) {
    if (!stack) return false;
    
    stack->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "STACK") return false;
        
        std::vector<std::string> temp;
        for (int i = 0; i < size; i++) {
            std::string value;
            iss >> value;
            temp.push_back(value);
        }
        
        // Загружаем в обратном порядке для стека
        for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
            stack->push(*it);
        }
    } else {
        std::string type = readStringBinary(is);
        if (type != "STACK") return false;
        
        std::string name = readStringBinary(is);
        int size = readIntBinary(is);
        
        std::vector<std::string> temp;
        for (int i = 0; i < size; i++) {
            temp.push_back(readStringBinary(is));
        }
        
        for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
            stack->push(*it);
        }
    }
    return true;
}

// Сериализация очереди
bool Serializer::serializeQueue(const Queue* queue, std::ostream& os, SerializationFormat format) {
    if (!queue) return false;
    
    if (format == SerializationFormat::TEXT) {
        os << "QUEUE " << queue->getName() << " " << queue->getSize();
        QueueNode* current = queue->getFront();
        while (current) {
            os << " " << current->getData();
            current = current->getNext();
        }
        os << "\n";
    } else {
        writeStringBinary("QUEUE", os);
        writeStringBinary(queue->getName(), os);
        writeIntBinary(queue->getSize(), os);
        
        QueueNode* current = queue->getFront();
        while (current) {
            writeStringBinary(current->getData(), os);
            current = current->getNext();
        }
    }
    return true;
}

bool Serializer::deserializeQueue(Queue* queue, std::istream& is, SerializationFormat format) {
    if (!queue) return false;
    
    queue->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "QUEUE") return false;
        
        for (int i = 0; i < size; i++) {
            std::string value;
            iss >> value;
            queue->push(value);
        }
    } else {
        std::string type = readStringBinary(is);
        if (type != "QUEUE") return false;
        
        std::string name = readStringBinary(is);
        int size = readIntBinary(is);
        
        for (int i = 0; i < size; i++) {
            std::string value = readStringBinary(is);
            queue->push(value);
        }
    }
    return true;
}

// Сериализация дерева
bool Serializer::serializeTree(const AVLTree* tree, std::ostream& os, SerializationFormat format) {
    if (!tree) return false;
    
    std::vector<int> values = tree->saveTree();
    
    if (format == SerializationFormat::TEXT) {
        os << "TREE " << tree->getName() << " " << values.size();
        for (int value : values) {
            os << " " << value;
        }
        os << "\n";
    } else {
        writeStringBinary("TREE", os);
        writeStringBinary(tree->getName(), os);
        writeIntBinary(values.size(), os);
        
        for (int value : values) {
            writeIntBinary(value, os);
        }
    }
    return true;
}

bool Serializer::deserializeTree(AVLTree* tree, std::istream& is, SerializationFormat format) {
    if (!tree) return false;
    
    tree->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "TREE") return false;
        
        for (int i = 0; i < size; i++) {
            int value;
            iss >> value;
            tree->insert(value);
        }
    } else {
        std::string type = readStringBinary(is);
        if (type != "TREE") return false;
        
        std::string name = readStringBinary(is);
        int size = readIntBinary(is);
        
        for (int i = 0; i < size; i++) {
            int value = readIntBinary(is);
            tree->insert(value);
        }
    }
    return true;
}

// Сериализация хеш-таблицы
bool Serializer::serializeHashTable(const HashTable* table, std::ostream& os, SerializationFormat format) {
    if (!table) return false;
    
    if (format == SerializationFormat::TEXT) {
        os << "HASH " << table->getName() << " " << table->getSize();
        
        for (int i = 0; i < table->getCapacity(); ++i) {
            HashEntry* current = table->getBuckets()[i];
            while (current) {
                os << " " << current->getKey() << " " << current->getValue();
                current = current->getNext();
            }
        }
        os << "\n";
    } else {
        writeStringBinary("HASH", os);
        writeStringBinary(table->getName(), os);
        writeIntBinary(table->getSize(), os);
        
        for (int i = 0; i < table->getCapacity(); ++i) {
            HashEntry* current = table->getBuckets()[i];
            while (current) {
                writeStringBinary(current->getKey(), os);
                writeStringBinary(current->getValue(), os);
                current = current->getNext();
            }
        }
    }
    return true;
}

bool Serializer::deserializeHashTable(HashTable* table, std::istream& is, SerializationFormat format) {
    if (!table) return false;
    
    table->cleanup();
    
    if (format == SerializationFormat::TEXT) {
        std::string line;
        std::getline(is, line);
        std::istringstream iss(line);
        std::string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "HASH") return false;
        
        for (int i = 0; i < size; i++) {
            std::string key, value;
            iss >> key >> value;
            table->insert(key, value);
        }
    } else {
        std::string type = readStringBinary(is);
        if (type != "HASH") return false;
        
        std::string name = readStringBinary(is);
        int size = readIntBinary(is);
        
        for (int i = 0; i < size; i++) {
            std::string key = readStringBinary(is);
            std::string value = readStringBinary(is);
            table->insert(key, value);
        }
    }
    return true;
}

// Сериализация всей базы данных
bool Serializer::serializeDatabase(const Database* db, const std::string& filename, SerializationFormat format) {
    std::ofstream file;
    
    if (format == SerializationFormat::BINARY) {
        file.open(filename, std::ios::binary);
    } else {
        file.open(filename);
    }
    
    if (!file.is_open()) {
        return false;
    }

    // Сериализуем все структуры
    for (int i = 0; i < db->arraysSize; ++i) {
        if (db->arrays[i]) {
            serializeArray(db->arrays[i], file, format);
        }
    }

    for (int i = 0; i < db->sllSize; ++i) {
        if (db->singlyLinkedLists[i]) {
            serializeSLL(db->singlyLinkedLists[i], file, format);
        }
    }

    for (int i = 0; i < db->dllSize; ++i) {
        if (db->doublyLinkedLists[i]) {
            serializeDLL(db->doublyLinkedLists[i], file, format);
        }
    }

    for (int i = 0; i < db->stacksSize; ++i) {
        if (db->stacks[i]) {
            serializeStack(db->stacks[i], file, format);
        }
    }

    for (int i = 0; i < db->queuesSize; ++i) {
        if (db->queues[i]) {
            serializeQueue(db->queues[i], file, format);
        }
    }

    for (int i = 0; i < db->treesSize; ++i) {
        if (db->trees[i]) {
            serializeTree(db->trees[i], file, format);
        }
    }

    for (int i = 0; i < db->hashTablesSize; ++i) {
        if (db->hashTables[i]) {
            serializeHashTable(db->hashTables[i], file, format);
        }
    }

    file.close();
    return true;
}

bool Serializer::deserializeDatabase(Database* db, const std::string& filename, SerializationFormat format) {
    std::ifstream file;
    
    if (format == SerializationFormat::BINARY) {
        file.open(filename, std::ios::binary);
    } else {
        file.open(filename);
    }
    
    if (!file.is_open()) {
        return false;
    }

    databaseCleanup(db);
    databaseInit(db);

    if (format == SerializationFormat::TEXT) {
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string type, name;
            iss >> type >> name;

            if (type == "ARRAY") {
                Array* arr = new Array(name); // Имя передаем в конструктор
                // Создаем новый поток для десериализации
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeArray(arr, line_stream, format)) {
                    databaseAddArray(db, arr);
                } else {
                    delete arr;
                }
            }
            else if (type == "SLL") {
                SinglyLinkedList* sll = new SinglyLinkedList(name); // Имя передаем в конструктор
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeSLL(sll, line_stream, format)) {
                    databaseAddSLL(db, sll);
                } else {
                    delete sll;
                }
            }
            else if (type == "DLL") {
                DoublyLinkedList* dll = new DoublyLinkedList(name); // Имя передаем в конструктор
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeDLL(dll, line_stream, format)) {
                    databaseAddDLL(db, dll);
                } else {
                    delete dll;
                }
            }
            else if (type == "STACK") {
                Stack* stack = new Stack(name); // Имя передаем в конструктор
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeStack(stack, line_stream, format)) {
                    databaseAddStack(db, stack);
                } else {
                    delete stack;
                }
            }
            else if (type == "QUEUE") {
                Queue* queue = new Queue(name); // Имя передаем в конструктор
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeQueue(queue, line_stream, format)) {
                    databaseAddQueue(db, queue);
                } else {
                    delete queue;
                }
            }
            else if (type == "TREE") {
                AVLTree* tree = new AVLTree(name); // Имя передаем в конструктор
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeTree(tree, line_stream, format)) {
                    databaseAddTree(db, tree);
                } else {
                    delete tree;
                }
            }
            else if (type == "HASH") {
                HashTable* table = new HashTable(name); // Имя передаем в конструктор
                std::stringstream line_stream;
                line_stream << line;
                if (deserializeHashTable(table, line_stream, format)) {
                    databaseAddHashTable(db, table);
                } else {
                    delete table;
                }
            }
        }
    } else {
        // Бинарный формат
        while (file.peek() != EOF) {
            std::streampos pos = file.tellg();
            std::string type = readStringBinary(file);
            file.seekg(pos);
            
            if (type == "ARRAY") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos); // Возвращаемся к началу записи
                
                Array* arr = new Array(name); // Имя передаем в конструктор
                if (deserializeArray(arr, file, format)) {
                    databaseAddArray(db, arr);
                } else {
                    delete arr;
                    break;
                }
            }
            else if (type == "SLL") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos);
                
                SinglyLinkedList* sll = new SinglyLinkedList(name);
                if (deserializeSLL(sll, file, format)) {
                    databaseAddSLL(db, sll);
                } else {
                    delete sll;
                    break;
                }
            }
            else if (type == "DLL") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos);
                
                DoublyLinkedList* dll = new DoublyLinkedList(name);
                if (deserializeDLL(dll, file, format)) {
                    databaseAddDLL(db, dll);
                } else {
                    delete dll;
                    break;
                }
            }
            else if (type == "STACK") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos);
                
                Stack* stack = new Stack(name);
                if (deserializeStack(stack, file, format)) {
                    databaseAddStack(db, stack);
                } else {
                    delete stack;
                    break;
                }
            }
            else if (type == "QUEUE") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos);
                
                Queue* queue = new Queue(name);
                if (deserializeQueue(queue, file, format)) {
                    databaseAddQueue(db, queue);
                } else {
                    delete queue;
                    break;
                }
            }
            else if (type == "TREE") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos);
                
                AVLTree* tree = new AVLTree(name);
                if (deserializeTree(tree, file, format)) {
                    databaseAddTree(db, tree);
                } else {
                    delete tree;
                    break;
                }
            }
            else if (type == "HASH") {
                std::string type_check = readStringBinary(file);
                std::string name = readStringBinary(file);
                file.seekg(pos);
                
                HashTable* table = new HashTable(name);
                if (deserializeHashTable(table, file, format)) {
                    databaseAddHashTable(db, table);
                } else {
                    delete table;
                    break;
                }
            }
            else {
                break;
            }
        }
    }

    file.close();
    return true;
}
