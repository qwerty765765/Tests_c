#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <string>
#include <vector>

class AVLNode {
private:
    int data;
    AVLNode* left;
    AVLNode* right;
    int height;

public:
    AVLNode(int value, AVLNode* leftNode = nullptr, AVLNode* rightNode = nullptr, int h = 1)
        : data(value), left(leftNode), right(rightNode), height(h) {}
    
    // Геттеры и сеттеры
    int getData() const { return data; }
    AVLNode* getLeft() const { return left; }
    AVLNode* getRight() const { return right; }
    void setLeft(AVLNode* node) { left = node; }
    void setRight(AVLNode* node) { right = node; }
    
    friend class AVLTree;
};

class AVLTree {
private:
    AVLNode* root;
    std::string name;

    // Приватные вспомогательные методы
    int height(AVLNode* node) const;
    int balanceFactor(AVLNode* node) const;
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* minValueNode(AVLNode* node) const;
    AVLNode* insertHelper(AVLNode* node, int value);
    AVLNode* deleteHelper(AVLNode* node, int value);
    AVLNode* searchHelper(AVLNode* node, int value) const;
    void printInOrderHelper(AVLNode* node) const;
    void printPreOrderHelper(AVLNode* node) const;
    void printPostOrderHelper(AVLNode* node) const;
    void cleanupHelper(AVLNode* node);
    int countElementsHelper(AVLNode* node) const;
    void saveTreeHelper(AVLNode* node, std::vector<int>& result) const;

public:
    AVLTree(const std::string& name = "");
    ~AVLTree();
    
    // Запрещаем копирование и присваивание
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    
    void insert(int value);
    void remove(int value);
    AVLNode* search(int value) const;
    void printInOrder() const;
    void printPreOrder() const;
    void printPostOrder() const;
    void cleanup();
    int countElements() const;
    std::vector<int> saveTree() const;
    
    // Геттеры и сеттеры
    const std::string& getName() const { return name; }
    AVLNode* getRoot() const { return root; }
    void setRoot(AVLNode* node) { root = node; }
    bool isEmpty() const { return root == nullptr; }
};

#endif
