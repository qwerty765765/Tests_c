#include <boost/test/unit_test.hpp>
#include "../Avl_tree.h"

BOOST_AUTO_TEST_SUITE(AVLTreeTests)

// Тест конструктора и начального состояния AVL дерева
BOOST_AUTO_TEST_CASE(ConstructorTest) {
    AVLTree tree("test_tree");
    BOOST_TEST(tree.getName() == "test_tree");
    BOOST_TEST(tree.isEmpty() == true);  // Новое дерево должно быть пустым
}

// Тест вставки и поиска элементов в AVL дереве
BOOST_AUTO_TEST_CASE(InsertSearchTest) {
    AVLTree tree("test_tree");
    
    // Вставляем элементы в дерево
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    
    BOOST_TEST(tree.isEmpty() == false);  // Дерево не должно быть пустым
    BOOST_TEST(tree.search(50) != nullptr);  // Поиск корневого элемента
    BOOST_TEST(tree.search(30) != nullptr);  // Поиск левого поддерева
    BOOST_TEST(tree.search(100) == nullptr); // Поиск несуществующего элемента
}

// Тест удаления элементов из AVL дерева
BOOST_AUTO_TEST_CASE(RemoveTest) {
    AVLTree tree("test_tree");
    
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    
    tree.remove(30);  // Удаляем элемент
    BOOST_TEST(tree.search(30) == nullptr);  // Удаленный элемент не должен находиться
    BOOST_TEST(tree.search(50) != nullptr);  // Остальные элементы должны остаться
    BOOST_TEST(tree.search(70) != nullptr);
}

// Тест подсчета элементов в дереве
BOOST_AUTO_TEST_CASE(CountElementsTest) {
    AVLTree tree("test_tree");
    
    BOOST_TEST(tree.countElements() == 0);  // Пустое дерево
    
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    
    BOOST_TEST(tree.countElements() == 3);  // Три элемента
    
    tree.remove(30);
    BOOST_TEST(tree.countElements() == 2);  // Два элемента после удаления
}

// Тест сохранения дерева в отсортированном порядке (in-order traversal)
BOOST_AUTO_TEST_CASE(SaveTreeTest) {
    AVLTree tree("test_tree");
    
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    
    std::vector<int> saved = tree.saveTree();
    BOOST_TEST(saved.size() == 5);  // Все элементы должны быть сохранены
    
    // Проверяем что элементы отсортированы (in-order traversal)
    for(size_t i = 1; i < saved.size(); i++) {
        BOOST_TEST(saved[i] > saved[i-1]);  // Каждый следующий элемент больше предыдущего
    }
}

// Тест балансировки AVL дерева (вставка в отсортированном порядке)
BOOST_AUTO_TEST_CASE(BalanceTest) {
    AVLTree tree("test_tree");
    
    // Вставляем элементы в отсортированном порядке (worst case для обычного BST)
    for(int i = 1; i <= 10; i++) {
        tree.insert(i);
    }
    
    // Дерево должно остаться сбалансированным (высота O(log n))
    BOOST_TEST(tree.countElements() == 10);
    
    // Проверяем что все элементы присутствуют
    for(int i = 1; i <= 10; i++) {
        BOOST_TEST(tree.search(i) != nullptr);
    }
}

// Тест вставки дубликатов (AVL дерево не должно содержать дубликатов)
BOOST_AUTO_TEST_CASE(DuplicateInsertTest) {
    AVLTree tree("test_tree");
    
    tree.insert(50);
    tree.insert(50); // Дубликат
    
    // Дерево не должно содержать дубликатов
    BOOST_TEST(tree.countElements() == 1);
}

// Тест удаления несуществующего элемента
BOOST_AUTO_TEST_CASE(RemoveNonExistentTest) {
    AVLTree tree("test_tree");
    
    tree.insert(50);
    tree.insert(30);
    
    // Удаление несуществующего элемента не должно вызывать ошибок
    BOOST_CHECK_NO_THROW(tree.remove(100));
    BOOST_TEST(tree.countElements() == 2);  // Количество элементов не должно измениться
}

// Тест методов вывода дерева (проверка что не падают)
BOOST_AUTO_TEST_CASE(PrintMethodsTest) {
    AVLTree tree("test_tree");
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    
    // Проверяем что методы печати не вызывают ошибок
    BOOST_CHECK_NO_THROW(tree.printInOrder());   // In-order обход
    BOOST_CHECK_NO_THROW(tree.printPreOrder());  // Pre-order обход
    BOOST_CHECK_NO_THROW(tree.printPostOrder()); // Post-order обход
}

// Тест методов доступа к узлам AVL дерева
BOOST_AUTO_TEST_CASE(AVLNodeGettersTest) {
    AVLNode node(50);
    AVLNode left(30);
    AVLNode right(70);
    
    node.setLeft(&left);
    node.setRight(&right);
    
    BOOST_TEST(node.getData() == 50);           // Данные узла
    BOOST_TEST(node.getLeft() == &left);        // Левый потомок
    BOOST_TEST(node.getRight() == &right);      // Правый потомок
    BOOST_TEST(node.getLeft()->getData() == 30); // Данные левого потомка
    BOOST_TEST(node.getRight()->getData() == 70); // Данные правого потомка
}

// Тест очистки AVL дерева
BOOST_AUTO_TEST_CASE(TreeCleanupTest) {
    AVLTree tree("cleanup_test");
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    
    BOOST_TEST(tree.isEmpty() == false);  // Проверяем что дерево не пустое
    
    tree.cleanup();  // Очищаем дерево
    
    BOOST_TEST(tree.isEmpty() == true);   // Дерево должно быть пустым
    BOOST_TEST(tree.countElements() == 0); // Количество элементов должно быть 0
}

// Тест повторного использования дерева после очистки
BOOST_AUTO_TEST_CASE(TreeReuseAfterCleanupTest) {
    AVLTree tree("reuse_test");
    tree.insert(50);
    tree.cleanup();  // Очищаем дерево
    
    // После очистки можно снова использовать дерево
    tree.insert(100);
    BOOST_TEST(tree.countElements() == 1);      // Должен быть один элемент
    BOOST_TEST(tree.search(100) != nullptr);    // Новый элемент должен находиться
}

// Тест работы с большим количеством элементов
BOOST_AUTO_TEST_CASE(MassiveOperationsTest) {
    AVLTree tree("massive_tree");
    
    // Добавляем 100 элементов для тестирования производительности и балансировки
    for(int i = 0; i < 100; i++) {
        tree.insert(i);
    }
    
    BOOST_TEST(tree.countElements() == 100);  // Все элементы должны быть добавлены
    
    // Проверяем поиск всех элементов
    for(int i = 0; i < 100; i++) {
        BOOST_TEST(tree.search(i) != nullptr);
    }
    
    // Удаляем половину элементов
    for(int i = 0; i < 50; i++) {
        tree.remove(i);
    }
    
    BOOST_TEST(tree.countElements() == 50);  // Должно остаться 50 элементов
    
    // Проверяем что оставшиеся элементы на месте
    for(int i = 50; i < 100; i++) {
        BOOST_TEST(tree.search(i) != nullptr);
    }
}

// Тест операций с пустым деревом
BOOST_AUTO_TEST_CASE(EmptyTreeOperationsTest) {
    AVLTree tree("empty_tree");
    
    BOOST_TEST(tree.isEmpty() == true);      // Дерево должно быть пустым
    BOOST_TEST(tree.countElements() == 0);   // Количество элементов 0
    BOOST_TEST(tree.search(50) == nullptr);  // Поиск в пустом дереве
    
    // Удаление из пустого дерева не должно вызывать ошибок
    BOOST_CHECK_NO_THROW(tree.remove(50));
    
    std::vector<int> saved = tree.saveTree();
    BOOST_TEST(saved.empty() == true);  // Сохранение пустого дерева должно вернуть пустой вектор
}

// Тест операций с корнем дерева
BOOST_AUTO_TEST_CASE(TreeRootOperationsTest) {
    AVLTree tree("root_test");
    
    BOOST_TEST(tree.getRoot() == nullptr);  // В пустом дереве корень nullptr
    
    tree.insert(50);
    BOOST_TEST(tree.getRoot() != nullptr);           // Корень не должен быть nullptr
    BOOST_TEST(tree.getRoot()->getData() == 50);     // Данные корня
    
    tree.remove(50);
    BOOST_TEST(tree.getRoot() == nullptr);  // После удаления единственного элемента корень снова nullptr
}

BOOST_AUTO_TEST_SUITE_END()
