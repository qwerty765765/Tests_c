#ifndef DATABASE_H
#define DATABASE_H

#include "Array.h"
#include "Singly_linked_list.h"
#include "Doubly_linked_list.h"
#include "Stack.h"
#include "Queue.h"
#include "Avl_tree.h"
#include "Hash_table.h"

struct Database {
    Array** arrays;
    int arraysCapacity;
    int arraysSize;
    
    SinglyLinkedList** singlyLinkedLists;
    int sllCapacity;
    int sllSize;
    
    DoublyLinkedList** doublyLinkedLists;
    int dllCapacity;
    int dllSize;
    
    Stack** stacks;
    int stacksCapacity;
    int stacksSize;
    
    Queue** queues;
    int queuesCapacity;
    int queuesSize;
    
    AVLTree** trees;
    int treesCapacity;
    int treesSize;
    
    HashTable** hashTables;
    int hashTablesCapacity;
    int hashTablesSize;
};

void databaseInit(Database* db);
void databaseCleanup(Database* db);
Array* databaseFindArray(Database* db, const std::string& name);
SinglyLinkedList* databaseFindSLL(Database* db, const std::string& name);
DoublyLinkedList* databaseFindDLL(Database* db, const std::string& name);
Stack* databaseFindStack(Database* db, const std::string& name);
Queue* databaseFindQueue(Database* db, const std::string& name);
AVLTree* databaseFindTree(Database* db, const std::string& name);
HashTable* databaseFindHashTable(Database* db, const std::string& name);
void databaseAddArray(Database* db, Array* arr);
void databaseAddSLL(Database* db, SinglyLinkedList* sll);
void databaseAddDLL(Database* db, DoublyLinkedList* dll);
void databaseAddStack(Database* db, Stack* stack);
void databaseAddQueue(Database* db, Queue* queue);
void databaseAddTree(Database* db, AVLTree* tree);
void databaseAddHashTable(Database* db, HashTable* table);

#endif
