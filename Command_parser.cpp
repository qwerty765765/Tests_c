#include "Command_parser.h"
#include "File_io.h"
#include "Serializer.h"
#include <iostream>
#include <sstream>
#include <string>

void processCommand(Database* db, const std::string& command) {
    std::istringstream iss(command);
    std::string action;
    iss >> action;

    if (action == "CREATE") {
        std::string type, name;
        iss >> type >> name;
        
        if (type == "ARRAY") {
            Array* arr = new Array(name);
            databaseAddArray(db, arr);
            std::cout << "Массив '" << name << "' создан." << std::endl;
        }
        else if (type == "SLL") {
            SinglyLinkedList* list = new SinglyLinkedList(name);
            databaseAddSLL(db, list);
            std::cout << "Односвязный список '" << name << "' создан." << std::endl;
        }
        else if (type == "DLL") {
            DoublyLinkedList* list = new DoublyLinkedList(name);
            databaseAddDLL(db, list);
            std::cout << "Двусвязный список '" << name << "' создан." << std::endl;
        }
        else if (type == "STACK") {
            Stack* stack = new Stack(name);
            databaseAddStack(db, stack);
            std::cout << "Стек '" << name << "' создан." << std::endl;
        }
        else if (type == "QUEUE") {
            Queue* queue = new Queue(name);
            databaseAddQueue(db, queue);
            std::cout << "Очередь '" << name << "' создан." << std::endl;
        }
        else if (type == "TREE") {
            AVLTree* tree = new AVLTree(name);
            databaseAddTree(db, tree);
            std::cout << "Дерево '" << name << "' создан." << std::endl;
        }
        else if (type == "HASH") {
            HashTable* table = new HashTable(name);
            databaseAddHashTable(db, table);
            std::cout << "Хеш-таблица '" << name << "' создан." << std::endl;
        }
    }
    // ========== МАССИВ (M) ==========
    else if (action == "MPUSH") {
        std::string name, value;
        iss >> name >> value;
        Array* arr = databaseFindArray(db, name);
        if (arr) {
            arr->pushBack(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "MINSERT") {
        std::string name, value;
        int index;
        iss >> name >> index >> value;
        Array* arr = databaseFindArray(db, name);
        if (arr) {
            try {
                arr->insert(index, value);
                std::cout << value << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "MDEL") {
        std::string name;
        int index;
        iss >> name >> index;
        Array* arr = databaseFindArray(db, name);
        if (arr) {
            try {
                arr->remove(index);
                std::cout << "TRUE" << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "MGET") {
        std::string name;
        int index;
        iss >> name >> index;
        Array* arr = databaseFindArray(db, name);
        if (arr) {
            try {
                std::string value = arr->get(index);
                std::cout << value << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "MREPLACE") {
        std::string name, value;
        int index;
        iss >> name >> index >> value;
        Array* arr = databaseFindArray(db, name);
        if (arr) {
            try {
                arr->replace(index, value);
                std::cout << value << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "MLENGTH") {
        std::string name;
        iss >> name;
        Array* arr = databaseFindArray(db, name);
        if (arr) {
            int length = arr->length();
            std::cout << length << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== ОДНОСВЯЗНЫЙ СПИСОК (F) ==========
    else if (action == "FPUSH_FRONT") {
        std::string name, value;
        iss >> name >> value;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->pushFront(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FPUSH_BACK") {
        std::string name, value;
        iss >> name >> value;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->pushBack(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FINSERT_BEFORE") {
        std::string name, target, value;
        iss >> name >> target >> value;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->insertBefore(target, value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FINSERT_AFTER") {
        std::string name, target, value;
        iss >> name >> target >> value;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->insertAfter(target, value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FDEL_FRONT") {
        std::string name;
        iss >> name;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->deleteFront();
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FDEL_BACK") {
        std::string name;
        iss >> name;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->deleteBack();
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FDEL_BEFORE") {
        std::string name, target;
        iss >> name >> target;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->deleteBefore(target);
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FDEL_AFTER") {
        std::string name, target;
        iss >> name >> target;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->deleteAfter(target);
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FDEL_VALUE") {
        std::string name, value;
        iss >> name >> value;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            list->deleteByValue(value);
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "FGET") {
        std::string name, value;
        iss >> name >> value;
        SinglyLinkedList* list = databaseFindSLL(db, name);
        if (list) {
            SLLNode* node = list->findByValue(value);
            if (node) {
                std::cout << "TRUE" << std::endl;
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== ДВУСВЯЗНЫЙ СПИСОК (L) ==========
    else if (action == "LPUSH_FRONT") {
        std::string name, value;
        iss >> name >> value;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->pushFront(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LPUSH_BACK") {
        std::string name, value;
        iss >> name >> value;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->pushBack(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LINSERT_BEFORE") {
        std::string name, target, value;
        iss >> name >> target >> value;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->insertBefore(target, value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LINSERT_AFTER") {
        std::string name, target, value;
        iss >> name >> target >> value;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->insertAfter(target, value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LDEL_FRONT") {
        std::string name;
        iss >> name;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->deleteFront();
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LDEL_BACK") {
        std::string name;
        iss >> name;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->deleteBack();
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LDEL_BEFORE") {
        std::string name, target;
        iss >> name >> target;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->deleteBefore(target);
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LDEL_AFTER") {
        std::string name, target;
        iss >> name >> target;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->deleteAfter(target);
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LDEL_VALUE") {
        std::string name, value;
        iss >> name >> value;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            list->deleteByValue(value);
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LGET") {
        std::string name, value;
        iss >> name >> value;
        DoublyLinkedList* list = databaseFindDLL(db, name);
        if (list) {
            DLLNode* node = list->findByValue(value);
            if (node) {
                std::cout << "TRUE" << std::endl;
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== ОЧЕРЕДЬ (Q) ==========
    else if (action == "QPUSH") {
        std::string name, value;
        iss >> name >> value;
        Queue* queue = databaseFindQueue(db, name);
        if (queue) {
            queue->push(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "QPOP") {
        std::string name;
        iss >> name;
        Queue* queue = databaseFindQueue(db, name);
        if (queue) {
            try {
                std::string value = queue->pop();
                std::cout << value << std::endl;
            } catch (const std::runtime_error& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "QPEEK") {
        std::string name;
        iss >> name;
        Queue* queue = databaseFindQueue(db, name);
        if (queue) {
            try {
                std::string value = queue->peek();
                std::cout << value << std::endl;
            } catch (const std::runtime_error& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== СТЕК (S) ==========
    else if (action == "SPUSH") {
        std::string name, value;
        iss >> name >> value;
        Stack* stack = databaseFindStack(db, name);
        if (stack) {
            stack->push(value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "SPOP") {
        std::string name;
        iss >> name;
        Stack* stack = databaseFindStack(db, name);
        if (stack) {
            try {
                std::string value = stack->pop();
                std::cout << value << std::endl;
            } catch (const std::runtime_error& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "SPEEK") {
        std::string name;
        iss >> name;
        Stack* stack = databaseFindStack(db, name);
        if (stack) {
            try {
                std::string value = stack->peek();
                std::cout << value << std::endl;
            } catch (const std::runtime_error& e) {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== ДЕРЕВО (T) ==========
    else if (action == "TINSERT") {
        std::string name, valueStr;
        iss >> name >> valueStr;
        try {
            int value = std::stoi(valueStr);
            AVLTree* tree = databaseFindTree(db, name);
            if (tree) {
                tree->insert(value);
                std::cout << value << std::endl;
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "TDEL") {
        std::string name, valueStr;
        iss >> name >> valueStr;
        try {
            int value = std::stoi(valueStr);
            AVLTree* tree = databaseFindTree(db, name);
            if (tree) {
                tree->remove(value);
                std::cout << "TRUE" << std::endl;
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "TGET") {
        std::string name, valueStr;
        iss >> name >> valueStr;
        try {
            int value = std::stoi(valueStr);
            AVLTree* tree = databaseFindTree(db, name);
            if (tree) {
                AVLNode* node = tree->search(value);
                if (node) {
                    std::cout << "TRUE" << std::endl;
                } else {
                    std::cout << "FALSE" << std::endl;
                }
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== ХЕШ-ТАБЛИЦА (H) ==========
    else if (action == "HINSERT") {
        std::string name, key, value;
        iss >> name >> key >> value;
        HashTable* table = databaseFindHashTable(db, name);
        if (table) {
            table->insert(key, value);
            std::cout << value << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "HGET") {
        std::string name, key;
        iss >> name >> key;
        HashTable* table = databaseFindHashTable(db, name);
        if (table) {
            std::string value;
            if (table->search(key, value)) {
                std::cout << value << std::endl;
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "HDEL") {
        std::string name, key;
        iss >> name >> key;
        HashTable* table = databaseFindHashTable(db, name);
        if (table) {
            if (table->remove(key)) {
                std::cout << "TRUE" << std::endl;
            } else {
                std::cout << "FALSE" << std::endl;
            }
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "HSIZE") {
        std::string name;
        iss >> name;
        HashTable* table = databaseFindHashTable(db, name);
        if (table) {
            int size = table->getSize();
            std::cout << size << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== PRINT ==========
    else if (action == "PRINT") {
        std::string type, name;
        iss >> type >> name;
        
        if (type == "ARRAY") {
            Array* arr = databaseFindArray(db, name);
            if (arr) {
                arr->print();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
        else if (type == "SLL") {
            SinglyLinkedList* list = databaseFindSLL(db, name);
            if (list) {
                list->print();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
        else if (type == "DLL") {
            DoublyLinkedList* list = databaseFindDLL(db, name);
            if (list) {
                list->printForward();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
        else if (type == "STACK") {
            Stack* stack = databaseFindStack(db, name);
            if (stack) {
                stack->print();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
        else if (type == "QUEUE") {
            Queue* queue = databaseFindQueue(db, name);
            if (queue) {
                queue->print();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
        else if (type == "TREE") {
            AVLTree* tree = databaseFindTree(db, name);
            if (tree) {
                tree->printInOrder();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
        else if (type == "HASH") {
            HashTable* table = databaseFindHashTable(db, name);
            if (table) {
                table->print();
            } else {
                std::cout << "FALSE" << std::endl;
            }
        }
    }
    // ========== СЕРИАЛИЗАЦИЯ ==========
    else if (action == "SAVE_TEXT") {
        std::string filename;
        iss >> filename;
        if (Serializer::serializeDatabase(db, filename, SerializationFormat::TEXT)) {
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "SAVE_BINARY") {
        std::string filename;
        iss >> filename;
        if (Serializer::serializeDatabase(db, filename, SerializationFormat::BINARY)) {
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LOAD_TEXT") {
        std::string filename;
        iss >> filename;
        if (Serializer::deserializeDatabase(db, filename, SerializationFormat::TEXT)) {
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LOAD_BINARY") {
        std::string filename;
        iss >> filename;
        if (Serializer::deserializeDatabase(db, filename, SerializationFormat::BINARY)) {
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    // ========== СТАРЫЕ КОМАНДЫ ФАЙЛОВ ==========
    else if (action == "SAVE") {
        std::string filename;
        iss >> filename;
        if (saveDatabaseToFile(db, filename)) {
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "LOAD") {
        std::string filename;
        iss >> filename;
        if (loadDatabaseFromFile(db, filename)) {
            std::cout << "TRUE" << std::endl;
        } else {
            std::cout << "FALSE" << std::endl;
        }
    }
    else if (action == "HELP") {
        std::cout << "=== Доступные команды ===" << std::endl;
        std::cout << "CREATE ARRAY|SLL|DLL|STACK|QUEUE|TREE|HASH <name>" << std::endl;
        std::cout << "MPUSH <name> <value> - Добавить в массив" << std::endl;
        std::cout << "MINSERT <name> <index> <value> - Вставить в массив" << std::endl;
        std::cout << "MDEL <name> <index> - Удалить из массива" << std::endl;
        std::cout << "MGET <name> <index> - Получить из массива" << std::endl;
        std::cout << "MREPLACE <name> <index> <value> - Заменить в массиве" << std::endl;
        std::cout << "MLENGTH <name> - Длина массива" << std::endl;
        std::cout << "FPUSH_FRONT <name> <value> - Добавить в начало SLL" << std::endl;
        std::cout << "FPUSH_BACK <name> <value> - Добавить в конец SLL" << std::endl;
        std::cout << "FINSERT_BEFORE <name> <target> <value> - Вставить перед в SLL" << std::endl;
        std::cout << "FINSERT_AFTER <name> <target> <value> - Вставить после в SLL" << std::endl;
        std::cout << "FDEL_FRONT <name> - Удалить из начала SLL" << std::endl;
        std::cout << "FDEL_BACK <name> - Удалить с конца SLL" << std::endl;
        std::cout << "FDEL_BEFORE <name> <target> - Удалить перед в SLL" << std::endl;
        std::cout << "FDEL_AFTER <name> <target> - Удалить после в SLL" << std::endl;
        std::cout << "FDEL_VALUE <name> <value> - Удалить по значению в SLL" << std::endl;
        std::cout << "FGET <name> <value> - Поиск в SLL" << std::endl;
        std::cout << "LPUSH_FRONT <name> <value> - Добавить в начало DLL" << std::endl;
        std::cout << "LPUSH_BACK <name> <value> - Добавить в конец DLL" << std::endl;
        std::cout << "LINSERT_BEFORE <name> <target> <value> - Вставить перед в DLL" << std::endl;
        std::cout << "LINSERT_AFTER <name> <target> <value> - Вставить после в DLL" << std::endl;
        std::cout << "LDEL_FRONT <name> - Удалить из начала DLL" << std::endl;
        std::cout << "LDEL_BACK <name> - Удалить с конца DLL" << std::endl;
        std::cout << "LDEL_BEFORE <name> <target> - Удалить перед в DLL" << std::endl;
        std::cout << "LDEL_AFTER <name> <target> - Удалить после в DLL" << std::endl;
        std::cout << "LDEL_VALUE <name> <value> - Удалить по значению в DLL" << std::endl;
        std::cout << "LGET <name> <value> - Поиск в DLL" << std::endl;
        std::cout << "SPUSH <name> <value> - Добавить в стек" << std::endl;
        std::cout << "SPOP <name> - Извлечь из стека" << std::endl;
        std::cout << "SPEEK <name> - Посмотреть вершину стека" << std::endl;
        std::cout << "QPUSH <name> <value> - Добавить в очередь" << std::endl;
        std::cout << "QPOP <name> - Извлечь из очереди" << std::endl;
        std::cout << "QPEEK <name> - Посмотреть начало очереди" << std::endl;
        std::cout << "TINSERT <name> <value> - Добавить в дерево" << std::endl;
        std::cout << "TDEL <name> <value> - Удалить из дерева" << std::endl;
        std::cout << "TGET <name> <value> - Поиск в дереве" << std::endl;
        std::cout << "HINSERT <name> <key> <value> - Вставить в хеш-таблицу" << std::endl;
        std::cout << "HGET <name> <key> - Получить из хеш-таблицы" << std::endl;
        std::cout << "HDEL <name> <key> - Удалить из хеш-таблицы" << std::endl;
        std::cout << "HSIZE <name> - Размер хеш-таблицы" << std::endl;
        std::cout << "PRINT <type> <name> - Вывести структуру" << std::endl;
        std::cout << "SAVE_TEXT <filename> - Сохранить базу в текстовом формате" << std::endl;
        std::cout << "SAVE_BINARY <filename> - Сохранить базу в бинарном формате" << std::endl;
        std::cout << "LOAD_TEXT <filename> - Загрузить базу из текстового формата" << std::endl;
        std::cout << "LOAD_BINARY <filename> - Загрузить базу из бинарного формата" << std::endl;
        std::cout << "SAVE <filename> - Сохранить базу (старый формат)" << std::endl;
        std::cout << "LOAD <filename> - Загрузить базу (старый формат)" << std::endl;
        std::cout << "HELP - Справка" << std::endl;
        std::cout << "EXIT - Выход" << std::endl;
        std::cout << "==========================" << std::endl;
    }
    else if (action == "EXIT") {
        // Ничего не делаем, выход обрабатывается в main
    }
    else {
        std::cout << "Неизвестная команда. Введите HELP для списка команд." << std::endl;
    }
}
