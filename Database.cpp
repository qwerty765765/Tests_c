#include "Database.h"
#include <iostream>

void databaseInit(Database* db) {
    db->arraysCapacity = 10;
    db->arraysSize = 0;
    db->arrays = new Array*[db->arraysCapacity];
    for (int i = 0; i < db->arraysCapacity; ++i) {
        db->arrays[i] = nullptr;
    }
    
    db->sllCapacity = 10;
    db->sllSize = 0;
    db->singlyLinkedLists = new SinglyLinkedList*[db->sllCapacity];
    for (int i = 0; i < db->sllCapacity; ++i) {
        db->singlyLinkedLists[i] = nullptr;
    }
    
    db->dllCapacity = 10;
    db->dllSize = 0;
    db->doublyLinkedLists = new DoublyLinkedList*[db->dllCapacity];
    for (int i = 0; i < db->dllCapacity; ++i) {
        db->doublyLinkedLists[i] = nullptr;
    }
    
    db->stacksCapacity = 10;
    db->stacksSize = 0;
    db->stacks = new Stack*[db->stacksCapacity];
    for (int i = 0; i < db->stacksCapacity; ++i) {
        db->stacks[i] = nullptr;
    }
    
    db->queuesCapacity = 10;
    db->queuesSize = 0;
    db->queues = new Queue*[db->queuesCapacity];
    for (int i = 0; i < db->queuesCapacity; ++i) {
        db->queues[i] = nullptr;
    }
    
    db->treesCapacity = 10;
    db->treesSize = 0;
    db->trees = new AVLTree*[db->treesCapacity];
    for (int i = 0; i < db->treesCapacity; ++i) {
        db->trees[i] = nullptr;
    }
    
    db->hashTablesCapacity = 10;
    db->hashTablesSize = 0;
    db->hashTables = new HashTable*[db->hashTablesCapacity];
    for (int i = 0; i < db->hashTablesCapacity; ++i) {
        db->hashTables[i] = nullptr;
    }
}

void databaseCleanup(Database* db) {
    // Очищаем массивы
    if (db->arrays) {
        for (int i = 0; i < db->arraysSize; ++i) {
            if (db->arrays[i]) {
                delete db->arrays[i];
                db->arrays[i] = nullptr;
            }
        }
        delete[] db->arrays;
        db->arrays = nullptr;
        db->arraysSize = 0;
        db->arraysCapacity = 0;
    }
    
    // Очищаем односвязные списки
    if (db->singlyLinkedLists) {
        for (int i = 0; i < db->sllSize; ++i) {
            if (db->singlyLinkedLists[i]) {
                delete db->singlyLinkedLists[i];
                db->singlyLinkedLists[i] = nullptr;
            }
        }
        delete[] db->singlyLinkedLists;
        db->singlyLinkedLists = nullptr;
        db->sllSize = 0;
        db->sllCapacity = 0;
    }
    
    // Очищаем двусвязные списки
    if (db->doublyLinkedLists) {
        for (int i = 0; i < db->dllSize; ++i) {
            if (db->doublyLinkedLists[i]) {
                delete db->doublyLinkedLists[i];
                db->doublyLinkedLists[i] = nullptr;
            }
        }
        delete[] db->doublyLinkedLists;
        db->doublyLinkedLists = nullptr;
        db->dllSize = 0;
        db->dllCapacity = 0;
    }
    
    // Очищаем стеки
    if (db->stacks) {
        for (int i = 0; i < db->stacksSize; ++i) {
            if (db->stacks[i]) {
                delete db->stacks[i];
                db->stacks[i] = nullptr;
            }
        }
        delete[] db->stacks;
        db->stacks = nullptr;
        db->stacksSize = 0;
        db->stacksCapacity = 0;
    }
    
    // Очищаем очереди
    if (db->queues) {
        for (int i = 0; i < db->queuesSize; ++i) {
            if (db->queues[i]) {
                delete db->queues[i];
                db->queues[i] = nullptr;
            }
        }
        delete[] db->queues;
        db->queues = nullptr;
        db->queuesSize = 0;
        db->queuesCapacity = 0;
    }
    
    // Очищаем деревья
    if (db->trees) {
        for (int i = 0; i < db->treesSize; ++i) {
            if (db->trees[i]) {
                delete db->trees[i];
                db->trees[i] = nullptr;
            }
        }
        delete[] db->trees;
        db->trees = nullptr;
        db->treesSize = 0;
        db->treesCapacity = 0;
    }
    
    // Очищаем хеш-таблицы
    if (db->hashTables) {
        for (int i = 0; i < db->hashTablesSize; ++i) {
            if (db->hashTables[i]) {
                delete db->hashTables[i];
                db->hashTables[i] = nullptr;
            }
        }
        delete[] db->hashTables;
        db->hashTables = nullptr;
        db->hashTablesSize = 0;
        db->hashTablesCapacity = 0;
    }
}

void databaseResizeArrays(Database* db, int newCapacity) {
    Array** newArrays = new Array*[newCapacity];
    for (int i = 0; i < newCapacity; ++i) {
        newArrays[i] = nullptr;
    }
    for (int i = 0; i < db->arraysSize; ++i) {
        newArrays[i] = db->arrays[i];
    }
    delete[] db->arrays;
    db->arrays = newArrays;
    db->arraysCapacity = newCapacity;
}

void databaseAddArray(Database* db, Array* arr) {
    if (!arr) return; // Защита от nullptr
    
    if (db->arraysSize >= db->arraysCapacity) {
        databaseResizeArrays(db, db->arraysCapacity * 2);
    }
    db->arrays[db->arraysSize] = arr;
    db->arraysSize++;
}

Array* databaseFindArray(Database* db, const std::string& name) {
    for (int i = 0; i < db->arraysSize; ++i) {
        if (db->arrays[i] && db->arrays[i]->getName() == name) {
            return db->arrays[i];
        }
    }
    return nullptr;
}

SinglyLinkedList* databaseFindSLL(Database* db, const std::string& name) {
    for (int i = 0; i < db->sllSize; ++i) {
        if (db->singlyLinkedLists[i] && db->singlyLinkedLists[i]->getName() == name) {
            return db->singlyLinkedLists[i];
        }
    }
    return nullptr;
}

DoublyLinkedList* databaseFindDLL(Database* db, const std::string& name) {
    for (int i = 0; i < db->dllSize; ++i) {
        if (db->doublyLinkedLists[i] && db->doublyLinkedLists[i]->getName() == name) {
            return db->doublyLinkedLists[i];
        }
    }
    return nullptr;
}

Stack* databaseFindStack(Database* db, const std::string& name) {
    for (int i = 0; i < db->stacksSize; ++i) {
        if (db->stacks[i] && db->stacks[i]->getName() == name) {
            return db->stacks[i];
        }
    }
    return nullptr;
}

Queue* databaseFindQueue(Database* db, const std::string& name) {
    for (int i = 0; i < db->queuesSize; ++i) {
        if (db->queues[i] && db->queues[i]->getName() == name) {
            return db->queues[i];
        }
    }
    return nullptr;
}

AVLTree* databaseFindTree(Database* db, const std::string& name) {
    for (int i = 0; i < db->treesSize; ++i) {
        if (db->trees[i] && db->trees[i]->getName() == name) {
            return db->trees[i];
        }
    }
    return nullptr;
}

HashTable* databaseFindHashTable(Database* db, const std::string& name) {
    for (int i = 0; i < db->hashTablesSize; ++i) {
        if (db->hashTables[i] && db->hashTables[i]->getName() == name) {
            return db->hashTables[i];
        }
    }
    return nullptr;
}

void databaseAddSLL(Database* db, SinglyLinkedList* sll) {
    if (!sll) return; // Защита от nullptr
    
    if (db->sllSize >= db->sllCapacity) {
        int newCapacity = db->sllCapacity * 2;
        SinglyLinkedList** newSLL = new SinglyLinkedList*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            newSLL[i] = nullptr;
        }
        for (int i = 0; i < db->sllSize; ++i) {
            newSLL[i] = db->singlyLinkedLists[i];
        }
        delete[] db->singlyLinkedLists;
        db->singlyLinkedLists = newSLL;
        db->sllCapacity = newCapacity;
    }
    db->singlyLinkedLists[db->sllSize] = sll;
    db->sllSize++;
}

void databaseAddDLL(Database* db, DoublyLinkedList* dll) {
    if (!dll) return; // Защита от nullptr
    
    if (db->dllSize >= db->dllCapacity) {
        int newCapacity = db->dllCapacity * 2;
        DoublyLinkedList** newDLL = new DoublyLinkedList*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            newDLL[i] = nullptr;
        }
        for (int i = 0; i < db->dllSize; ++i) {
            newDLL[i] = db->doublyLinkedLists[i];
        }
        delete[] db->doublyLinkedLists;
        db->doublyLinkedLists = newDLL;
        db->dllCapacity = newCapacity;
    }
    db->doublyLinkedLists[db->dllSize] = dll;
    db->dllSize++;
}

void databaseAddStack(Database* db, Stack* stack) {
    if (!stack) return; // Защита от nullptr
    
    if (db->stacksSize >= db->stacksCapacity) {
        int newCapacity = db->stacksCapacity * 2;
        Stack** newStacks = new Stack*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            newStacks[i] = nullptr;
        }
        for (int i = 0; i < db->stacksSize; ++i) {
            newStacks[i] = db->stacks[i];
        }
        delete[] db->stacks;
        db->stacks = newStacks;
        db->stacksCapacity = newCapacity;
    }
    db->stacks[db->stacksSize] = stack;
    db->stacksSize++;
}

void databaseAddQueue(Database* db, Queue* queue) {
    if (!queue) return; // Защита от nullptr
    
    if (db->queuesSize >= db->queuesCapacity) {
        int newCapacity = db->queuesCapacity * 2;
        Queue** newQueues = new Queue*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            newQueues[i] = nullptr;
        }
        for (int i = 0; i < db->queuesSize; ++i) {
            newQueues[i] = db->queues[i];
        }
        delete[] db->queues;
        db->queues = newQueues;
        db->queuesCapacity = newCapacity;
    }
    db->queues[db->queuesSize] = queue;
    db->queuesSize++;
}

void databaseAddTree(Database* db, AVLTree* tree) {
    if (!tree) return; // Защита от nullptr
    
    if (db->treesSize >= db->treesCapacity) {
        int newCapacity = db->treesCapacity * 2;
        AVLTree** newTrees = new AVLTree*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            newTrees[i] = nullptr;
        }
        for (int i = 0; i < db->treesSize; ++i) {
            newTrees[i] = db->trees[i];
        }
        delete[] db->trees;
        db->trees = newTrees;
        db->treesCapacity = newCapacity;
    }
    db->trees[db->treesSize] = tree;
    db->treesSize++;
}

void databaseAddHashTable(Database* db, HashTable* table) {
    if (!table) return; // Защита от nullptr
    
    if (db->hashTablesSize >= db->hashTablesCapacity) {
        int newCapacity = db->hashTablesCapacity * 2;
        HashTable** newHashTables = new HashTable*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            newHashTables[i] = nullptr;
        }
        for (int i = 0; i < db->hashTablesSize; ++i) {
            newHashTables[i] = db->hashTables[i];
        }
        delete[] db->hashTables;
        db->hashTables = newHashTables;
        db->hashTablesCapacity = newCapacity;
    }
    db->hashTables[db->hashTablesSize] = table;
    db->hashTablesSize++;
}
