#include <boost/test/unit_test.hpp>
#include "../Doubly_linked_list.h"

BOOST_AUTO_TEST_SUITE(DoublyLinkedListTests)

// Тест конструктора и начального состояния двусвязного списка
BOOST_AUTO_TEST_CASE(ConstructorTest) {
    DoublyLinkedList list("test_dll");
    BOOST_TEST(list.getName() == "test_dll");
    BOOST_TEST(list.isEmpty() == true);  // Новый список должен быть пустым
}

// Тест добавления элементов в начало списка
BOOST_AUTO_TEST_CASE(PushFrontTest) {
    DoublyLinkedList list("test_dll");
    
    list.pushFront("value1");
    // В списке из одного элемента голова и хвост совпадают
    BOOST_TEST(list.getHead()->getData() == "value1");
    BOOST_TEST(list.getTail()->getData() == "value1");
    
    list.pushFront("value2");
    BOOST_TEST(list.getHead()->getData() == "value2");  // Новая голова
    BOOST_TEST(list.getHead()->getNext()->getData() == "value1");  // Старая голова теперь второй
    BOOST_TEST(list.getTail()->getPrev()->getData() == "value2");  // Обратная связь от хвоста
}

// Тест добавления элементов в конец списка
BOOST_AUTO_TEST_CASE(PushBackTest) {
    DoublyLinkedList list("test_dll");
    
    list.pushBack("value1");
    BOOST_TEST(list.getTail()->getData() == "value1");  // Хвост указывает на добавленный элемент
    
    list.pushBack("value2");
    BOOST_TEST(list.getTail()->getData() == "value2");  // Хвост обновился
    BOOST_TEST(list.getTail()->getPrev()->getData() == "value1");  // Обратная связь работает
}

// Тест вставки элемента перед указанным значением
BOOST_AUTO_TEST_CASE(InsertBeforeTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value3");
    
    // Вставляем "value2" перед "value3"
    list.insertBefore("value3", "value2");
    BOOST_TEST(list.getHead()->getNext()->getData() == "value2");  // Второй элемент
    BOOST_TEST(list.getTail()->getPrev()->getData() == "value2");  // Обратная связь от хвоста
}

// Тест вставки элемента после указанного значения
BOOST_AUTO_TEST_CASE(InsertAfterTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value3");
    
    // Вставляем "value2" после "value1"
    list.insertAfter("value1", "value2");
    BOOST_TEST(list.getHead()->getNext()->getData() == "value2");  // Второй элемент
    BOOST_TEST(list.getTail()->getPrev()->getData() == "value2");  // Обратная связь от хвоста
}

// Тест удаления элемента перед указанным значением
BOOST_AUTO_TEST_CASE(DeleteBeforeTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value3");
    
    list.deleteBefore("value3");  // Удаляем "value2"
    BOOST_TEST(list.getHead()->getNext()->getData() == "value3");  // Теперь второй элемент "value3"
}

// Тест удаления элемента после указанного значения
BOOST_AUTO_TEST_CASE(DeleteAfterTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value3");
    
    list.deleteAfter("value1");  // Удаляем "value2"
    BOOST_TEST(list.getHead()->getNext()->getData() == "value3");  // Теперь второй элемент "value3"
}

// Тест поиска элемента по значению
BOOST_AUTO_TEST_CASE(FindByValueTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    DLLNode* found = list.findByValue("value2");
    BOOST_TEST(found != nullptr);  // Элемент должен быть найден
    BOOST_TEST(found->getData() == "value2");  // Данные должны совпадать
}

// Тест операций над пустым двусвязным списком
BOOST_AUTO_TEST_CASE(EmptyListOperationsTest) {
    DoublyLinkedList list("empty_dll");
    
    // Все операции удаления на пустом списке не должны вызывать ошибок
    BOOST_CHECK_NO_THROW(list.deleteFront());
    BOOST_CHECK_NO_THROW(list.deleteBack());
    BOOST_CHECK_NO_THROW(list.deleteByValue("nonexistent"));
    BOOST_CHECK_NO_THROW(list.deleteBefore("nonexistent"));
    BOOST_CHECK_NO_THROW(list.deleteAfter("nonexistent"));
    
    // Поиск несуществующего элемента должен возвращать nullptr
    DLLNode* found = list.findByValue("nonexistent");
    BOOST_TEST(found == nullptr);
    
    // Список должен остаться пустым
    BOOST_TEST(list.isEmpty() == true);
}

// Тест удаления всех элементов с указанным значением
BOOST_AUTO_TEST_CASE(DeleteByValueMultipleTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value1");  // Дубликат
    list.pushBack("value3");
    
    // Удаляем все вхождения "value1"
    list.deleteByValue("value1");
    // Оба элемента "value1" должны быть удалены
    BOOST_TEST(list.getHead()->getData() == "value2");  // Новая голова
    BOOST_TEST(list.getTail()->getData() == "value3");  // Хвост остался
}

// Тест двунаправленного обхода списка
BOOST_AUTO_TEST_CASE(ForwardBackwardTraversalTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value3");
    
    // Проверка прямого обхода от головы к хвосту
    DLLNode* current = list.getHead();
    BOOST_TEST(current->getData() == "value1");
    current = current->getNext();
    BOOST_TEST(current->getData() == "value2");
    current = current->getNext();
    BOOST_TEST(current->getData() == "value3");
    
    // Проверка обратного обхода от хвоста к голове
    current = list.getTail();
    BOOST_TEST(current->getData() == "value3");
    current = current->getPrev();
    BOOST_TEST(current->getData() == "value2");
    current = current->getPrev();
    BOOST_TEST(current->getData() == "value1");
}

// Тест методов вывода списка (проверка что не падают)
BOOST_AUTO_TEST_CASE(PrintMethodsTest) {
    DoublyLinkedList list("test_dll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    // Проверяем что методы печати не вызывают ошибок
    BOOST_CHECK_NO_THROW(list.printForward());
    BOOST_CHECK_NO_THROW(list.printBackward());
}

// Тест методов доступа к узлам двусвязного списка
BOOST_AUTO_TEST_CASE(NodeGettersTest) {
    DoublyLinkedList list("node_test");
    list.pushBack("value1");
    list.pushBack("value2");
    
    DLLNode* head = list.getHead();
    BOOST_TEST(head->getData() == "value1");  // Данные головы
    BOOST_TEST(head->getNext()->getData() == "value2");  // Следующий элемент
    BOOST_TEST(head->getPrev() == nullptr);  // У головы не должно быть предыдущего
    
    DLLNode* tail = list.getTail();
    BOOST_TEST(tail->getData() == "value2");  // Данные хвоста
    BOOST_TEST(tail->getPrev()->getData() == "value1");  // Предыдущий элемент
    BOOST_TEST(tail->getNext() == nullptr);  // У хвоста не должно быть следующего
}

// Тест работы с большим количеством элементов
BOOST_AUTO_TEST_CASE(MassiveOperationsTest) {
    DoublyLinkedList list("massive_dll");
    
    // Добавляем много элементов для тестирования производительности
    for(int i = 0; i < 1000; i++) {
        list.pushBack("value" + std::to_string(i));
    }
    
    // Проверяем что элементы доступны
    BOOST_TEST(list.findByValue("value500") != nullptr);
    
    // Последовательно удаляем все элементы с начала
    for(int i = 0; i < 1000; i++) {
        list.deleteFront();
    }
    
    BOOST_TEST(list.isEmpty() == true);  // Список должен быть пустым
}

// Тест полной очистки двусвязного списка
BOOST_AUTO_TEST_CASE(CleanupTest) {
    DoublyLinkedList list("cleanup_test");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value3");
    
    BOOST_TEST(list.isEmpty() == false);  // Проверяем что список не пустой
    
    list.cleanup();  // Очищаем список
    
    // После очистки список должен быть пустым
    BOOST_TEST(list.isEmpty() == true);
    BOOST_TEST(list.getHead() == nullptr);  // Голова должна быть nullptr
    BOOST_TEST(list.getTail() == nullptr);  // Хвост должен быть nullptr
}

BOOST_AUTO_TEST_SUITE_END()
