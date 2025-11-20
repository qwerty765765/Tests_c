#include "Avl_tree.h"
#include <iostream>
#include <algorithm>
#include <vector>

AVLTree::AVLTree(const std::string& name) : root(nullptr), name(name) {}

AVLTree::~AVLTree() {
    cleanup();
}

int AVLTree::height(AVLNode* node) const {
    return node ? node->height : 0;
}

int AVLTree::balanceFactor(AVLNode* node) const {
    return node ? height(node->left) - height(node->right) : 0;
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    y->height = std::max(height(y->left), height(y->right)) + 1;
    x->height = std::max(height(x->left), height(x->right)) + 1;
    
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    
    y->left = x;
    x->right = T2;
    
    x->height = std::max(height(x->left), height(x->right)) + 1;
    y->height = std::max(height(y->left), height(y->right)) + 1;
    
    return y;
}

AVLNode* AVLTree::minValueNode(AVLNode* node) const {
    AVLNode* current = node;
    while (current && current->left) {
        current = current->left;
    }
    return current;
}

AVLNode* AVLTree::insertHelper(AVLNode* node, int value) {
    if (!node) {
        return new AVLNode(value);
    }
    
    if (value < node->data) {
        node->left = insertHelper(node->left, value);
    } else if (value > node->data) {
        node->right = insertHelper(node->right, value);
    } else {
        return node; // Duplicate values not allowed
    }
    
    node->height = 1 + std::max(height(node->left), height(node->right));
    
    int balance = balanceFactor(node);
    
    // Left Left Case
    if (balance > 1 && value < node->left->data) {
        return rotateRight(node);
    }
    
    // Right Right Case
    if (balance < -1 && value > node->right->data) {
        return rotateLeft(node);
    }
    
    // Left Right Case
    if (balance > 1 && value > node->left->data) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    // Right Left Case
    if (balance < -1 && value < node->right->data) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    return node;
}

void AVLTree::insert(int value) {
    root = insertHelper(root, value);
}

// ИСПРАВЛЕННЫЙ метод удаления
AVLNode* AVLTree::deleteHelper(AVLNode* node, int value) {
    if (!node) {
        return node;
    }
    
    if (value < node->data) {
        node->left = deleteHelper(node->left, value);
    } else if (value > node->data) {
        node->right = deleteHelper(node->right, value);
    } else {
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            
            if (!temp) {
                // Нет потомков - просто удаляем узел
                delete node;
                return nullptr;
            } else {
                // Один потомок - копируем данные потомка в текущий узел
                node->data = temp->data;
                node->left = temp->left;
                node->right = temp->right;
                node->height = temp->height;
                delete temp;
            }
        } else {
            // Два потомка - находим минимальный в правом поддереве
            AVLNode* temp = minValueNode(node->right);
            node->data = temp->data;
            node->right = deleteHelper(node->right, temp->data);
        }
    }
    
    if (!node) {
        return node;
    }
    
    node->height = 1 + std::max(height(node->left), height(node->right));
    
    int balance = balanceFactor(node);
    
    // Left Left Case
    if (balance > 1 && balanceFactor(node->left) >= 0) {
        return rotateRight(node);
    }
    
    // Left Right Case
    if (balance > 1 && balanceFactor(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    // Right Right Case
    if (balance < -1 && balanceFactor(node->right) <= 0) {
        return rotateLeft(node);
    }
    
    // Right Left Case
    if (balance < -1 && balanceFactor(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    return node;
}

void AVLTree::remove(int value) {
    root = deleteHelper(root, value);
}

AVLNode* AVLTree::searchHelper(AVLNode* node, int value) const {
    if (!node || node->data == value) {
        return node;
    }
    
    if (value < node->data) {
        return searchHelper(node->left, value);
    }
    return searchHelper(node->right, value);
}

AVLNode* AVLTree::search(int value) const {
    return searchHelper(root, value);
}

void AVLTree::printInOrderHelper(AVLNode* node) const {
    if (node) {
        printInOrderHelper(node->left);
        std::cout << node->data << " ";
        printInOrderHelper(node->right);
    }
}

void AVLTree::printInOrder() const {
    std::cout << "Дерево '" << name << "' in-order: ";
    printInOrderHelper(root);
    std::cout << std::endl;
}

void AVLTree::printPreOrderHelper(AVLNode* node) const {
    if (node) {
        std::cout << node->data << " ";
        printPreOrderHelper(node->left);
        printPreOrderHelper(node->right);
    }
}

void AVLTree::printPreOrder() const {
    std::cout << "Дерево '" << name << "' pre-order: ";
    printPreOrderHelper(root);
    std::cout << std::endl;
}

void AVLTree::printPostOrderHelper(AVLNode* node) const {
    if (node) {
        printPostOrderHelper(node->left);
        printPostOrderHelper(node->right);
        std::cout << node->data << " ";
    }
}

void AVLTree::printPostOrder() const {
    std::cout << "Дерево '" << name << "' post-order: ";
    printPostOrderHelper(root);
    std::cout << std::endl;
}

void AVLTree::cleanupHelper(AVLNode* node) {
    if (node) {
        cleanupHelper(node->left);
        cleanupHelper(node->right);
        delete node;
    }
}

void AVLTree::cleanup() {
    cleanupHelper(root);
    root = nullptr;
}

int AVLTree::countElementsHelper(AVLNode* node) const {
    if (!node) return 0;
    return 1 + countElementsHelper(node->left) + countElementsHelper(node->right);
}

int AVLTree::countElements() const {
    return countElementsHelper(root);
}

void AVLTree::saveTreeHelper(AVLNode* node, std::vector<int>& result) const {
    if (node) {
        saveTreeHelper(node->left, result);
        result.push_back(node->data);
        saveTreeHelper(node->right, result);
    }
}

std::vector<int> AVLTree::saveTree() const {
    std::vector<int> result;
    saveTreeHelper(root, result);
    return result;
}
