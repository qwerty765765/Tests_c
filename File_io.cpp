#include "File_io.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <functional>
#include <algorithm>

void saveTreeHelper(std::ofstream& file, AVLNode* node) {
    if (!node) return;
    saveTreeHelper(file, node->getLeft());
    file << " " << node->getData();
    saveTreeHelper(file, node->getRight());
}

// Вспомогательная функция для подсчета элементов в дереве
int countTreeElements(AVLNode* node) {
    if (!node) return 0;
    return 1 + countTreeElements(node->getLeft()) + countTreeElements(node->getRight());
}

bool saveDatabaseToFile(const Database* db, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    // Save arrays
    for (int i = 0; i < db->arraysSize; ++i) {
        Array* arr = db->arrays[i];
        if (!arr) continue;
        
        file << "ARRAY " << arr->getName() << " " << arr->length();
        for (int j = 0; j < arr->length(); j++) {
            file << " " << arr->get(j);
        }
        file << "\n";
    }

    // Save singly linked lists
    for (int i = 0; i < db->sllSize; ++i) {
        SinglyLinkedList* list = db->singlyLinkedLists[i];
        if (!list) continue;
        
        file << "SLL " << list->getName();
        int count = 0;
        SLLNode* current = list->getHead();
        while (current) {
            count++;
            current = current->getNext();
        }
        file << " " << count;
        current = list->getHead();
        while (current) {
            file << " " << current->getData();
            current = current->getNext();
        }
        file << "\n";
    }

    // Save doubly linked lists
    for (int i = 0; i < db->dllSize; ++i) {
        DoublyLinkedList* list = db->doublyLinkedLists[i];
        if (!list) continue;
        
        file << "DLL " << list->getName();
        int count = 0;
        DLLNode* current = list->getHead();
        while (current) {
            count++;
            current = current->getNext();
        }
        file << " " << count;
        current = list->getHead();
        while (current) {
            file << " " << current->getData();
            current = current->getNext();
        }
        file << "\n";
    }

    // Save stacks
    for (int i = 0; i < db->stacksSize; ++i) {
        Stack* stack = db->stacks[i];
        if (!stack) continue;
        
        file << "STACK " << stack->getName() << " " << stack->getSize();
        StackNode* current = stack->getTop();
        while (current) {
            file << " " << current->getData();
            current = current->getNext();
        }
        file << "\n";
    }

    // Save queues
    for (int i = 0; i < db->queuesSize; ++i) {
        Queue* queue = db->queues[i];
        if (!queue) continue;
        
        file << "QUEUE " << queue->getName() << " " << queue->getSize();
        QueueNode* current = queue->getFront();
        while (current) {
            file << " " << current->getData();
            current = current->getNext();
        }
        file << "\n";
    }

    // Save trees
    for (int i = 0; i < db->treesSize; ++i) {
        AVLTree* tree = db->trees[i];
        if (!tree) continue;
        
        file << "TREE " << tree->getName();
        int count = countTreeElements(tree->getRoot());
        file << " " << count;
        saveTreeHelper(file, tree->getRoot());
        file << "\n";
    }

    // Save hash tables
    for (int i = 0; i < db->hashTablesSize; ++i) {
        HashTable* table = db->hashTables[i];
        if (!table) continue;
        
        file << "HASH " << table->getName() << " " << table->getSize();
        
        // Сохраняем все пары ключ-значение
        for (int j = 0; j < table->getCapacity(); ++j) {
            HashEntry* current = table->getBuckets()[j];
            while (current) {
                file << " " << current->getKey() << " " << current->getValue();
                current = current->getNext();
            }
        }
        file << "\n";
    }

    file.close();
    return true;
}

AVLNode* loadTreeHelper(std::istringstream& iss, int count) {
    if (count <= 0) return nullptr;
    
    // Создаем вектор значений
    std::vector<int> values;
    for (int i = 0; i < count; i++) {
        int value;
        iss >> value;
        values.push_back(value);
    }
    
    // Создаем дерево вручную (без avlInsert)
    // Просто создаем сбалансированное дерево из отсортированных значений
    std::sort(values.begin(), values.end());
    
    // Функция для создания сбалансированного BST
    std::function<AVLNode*(int, int)> createBalancedBST = [&](int start, int end) -> AVLNode* {
        if (start > end) return nullptr;
        
        int mid = (start + end) / 2;
        AVLNode* node = new AVLNode(values[mid]);
        node->setLeft(createBalancedBST(start, mid - 1));
        node->setRight(createBalancedBST(mid + 1, end));
        
        return node;
    };
    
    return createBalancedBST(0, values.size() - 1);
}

bool loadDatabaseFromFile(Database* db, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    databaseCleanup(db);
    databaseInit(db);

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string type, name;
        iss >> type >> name;

        if (type == "ARRAY") {
            Array* arr = new Array(name);
            int size;
            iss >> size;
            for (int i = 0; i < size; i++) {
                std::string item;
                iss >> item;
                arr->pushBack(item);
            }
            databaseAddArray(db, arr);
        }
        else if (type == "SLL") {
            SinglyLinkedList* list = new SinglyLinkedList(name);
            int size;
            iss >> size;
            for (int i = 0; i < size; i++) {
                std::string item;
                iss >> item;
                list->pushBack(item);
            }
            databaseAddSLL(db, list);
        }
        else if (type == "DLL") {
            DoublyLinkedList* list = new DoublyLinkedList(name);
            int size;
            iss >> size;
            for (int i = 0; i < size; i++) {
                std::string item;
                iss >> item;
                list->pushBack(item);
            }
            databaseAddDLL(db, list);
        }
        else if (type == "STACK") {
            Stack* stack = new Stack(name);
            int size;
            iss >> size;
            // Для стека загружаем в обратном порядке
            std::vector<std::string> temp;
            for (int i = 0; i < size; i++) {
                std::string item;
                iss >> item;
                temp.push_back(item);
            }
            // Загружаем в обратном порядке чтобы сохранить порядок стека
            for (int i = temp.size() - 1; i >= 0; i--) {
                stack->push(temp[i]);
            }
            databaseAddStack(db, stack);
        }
        else if (type == "QUEUE") {
            Queue* queue = new Queue(name);
            int size;
            iss >> size;
            for (int i = 0; i < size; i++) {
                std::string item;
                iss >> item;
                queue->push(item);
            }
            databaseAddQueue(db, queue);
        }
        else if (type == "TREE") {
            AVLTree* tree = new AVLTree(name);
            int size;
            iss >> size;
            tree->setRoot(loadTreeHelper(iss, size));
            databaseAddTree(db, tree);
        }
        else if (type == "HASH") {
            HashTable* table = new HashTable(name);
            int size;
            iss >> size;
            
            for (int i = 0; i < size; i++) {
                std::string key, value;
                iss >> key >> value;
                table->insert(key, value);
            }
            databaseAddHashTable(db, table);
        }
    }

    file.close();
    return true;
}
