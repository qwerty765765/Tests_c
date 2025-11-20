#include <boost/test/unit_test.hpp>
#include "../Singly_linked_list.h"

BOOST_AUTO_TEST_SUITE(SinglyLinkedListTests)

// Тест конструктора и начального состояния списка
BOOST_AUTO_TEST_CASE(ConstructorTest) {
    SinglyLinkedList list("test_sll");
    BOOST_TEST(list.getName() == "test_sll");
    BOOST_TEST(list.isEmpty() == true);  // Новый список должен быть пустым
}

// Тест добавления элементов в начало списка
BOOST_AUTO_TEST_CASE(PushFrontTest) {
    SinglyLinkedList list("test_sll");
    
    list.pushFront("value1");
    BOOST_TEST(list.isEmpty() == false);  // Список больше не пустой
    BOOST_TEST(list.getHead()->getData() == "value1");  // Голова содержит добавленный элемент
    
    list.pushFront("value2");
    BOOST_TEST(list.getHead()->getData() == "value2");  // Новая голова
    // Старый элемент должен быть вторым в списке
}

// Тест добавления элементов в конец списка
BOOST_AUTO_TEST_CASE(PushBackTest) {
    SinglyLinkedList list("test_sll");
    
    list.pushBack("value1");
    // В списке из одного элемента голова и хвост совпадают
    BOOST_TEST(list.getHead()->getData() == "value1");
    BOOST_TEST(list.getTail()->getData() == "value1");
    
    list.pushBack("value2");
    BOOST_TEST(list.getTail()->getData() == "value2");  // Хвост обновился
    BOOST_TEST(list.getHead()->getData() == "value1");  // Голова осталась прежней
}

// Тест вставки элемента перед указанным значением
BOOST_AUTO_TEST_CASE(InsertBeforeTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value3");
    
    // Вставляем "value2" перед "value3"
    list.insertBefore("value3", "value2");
    BOOST_TEST(list.getHead()->getNext()->getData() == "value2");  // Второй элемент должен быть "value2"
}

// Тест вставки элемента после указанного значения
BOOST_AUTO_TEST_CASE(InsertAfterTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value3");
    
    // Вставляем "value2" после "value1"
    list.insertAfter("value1", "value2");
    BOOST_TEST(list.getHead()->getNext()->getData() == "value2");  // Второй элемент должен быть "value2"
}

// Тест удаления первого элемента списка
BOOST_AUTO_TEST_CASE(DeleteFrontTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    list.deleteFront();
    BOOST_TEST(list.getHead()->getData() == "value2");  // Второй элемент стал первым
}

// Тест удаления последнего элемента списка
BOOST_AUTO_TEST_CASE(DeleteBackTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    list.deleteBack();
    BOOST_TEST(list.getTail()->getData() == "value1");  // Первый элемент стал последним
}

// Тест удаления элемента по значению
BOOST_AUTO_TEST_CASE(DeleteByValueTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value3");
    
    list.deleteByValue("value2");  // Удаляем средний элемент
    // После удаления второй элемент должен быть "value3"
    BOOST_TEST(list.getHead()->getNext()->getData() == "value3");
}

// Тест поиска элемента по значению
BOOST_AUTO_TEST_CASE(FindByValueTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    SLLNode* found = list.findByValue("value2");
    BOOST_TEST(found != nullptr);  // Элемент должен быть найден
    BOOST_TEST(found->getData() == "value2");  // Данные должны совпадать
    
    SLLNode* notFound = list.findByValue("value3");
    BOOST_TEST(notFound == nullptr);  // Несуществующий элемент не должен быть найден
}

// Тест полной очистки списка
BOOST_AUTO_TEST_CASE(CleanupTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    BOOST_TEST(list.isEmpty() == false);  // Проверяем что список не пустой перед очисткой
    
    list.cleanup();  // Очищаем список
    
    // После очистки список должен быть пустым
    BOOST_TEST(list.isEmpty() == true);
    BOOST_TEST(list.getHead() == nullptr);  // Голова должна быть nullptr
    BOOST_TEST(list.getTail() == nullptr);  // Хвост должен быть nullptr
}

// Тест операций над пустым списком
BOOST_AUTO_TEST_CASE(EmptyListOperationsTest) {
    SinglyLinkedList list("empty_sll");
    
    // Операции удаления на пустом списке не должны вызывать ошибок
    BOOST_CHECK_NO_THROW(list.deleteFront());
    BOOST_CHECK_NO_THROW(list.deleteBack());
    BOOST_CHECK_NO_THROW(list.deleteByValue("nonexistent"));
    
    // Поиск несуществующего элемента должен возвращать nullptr
    SLLNode* found = list.findByValue("nonexistent");
    BOOST_TEST(found == nullptr);
    
    // Список должен остаться пустым после операций
    BOOST_TEST(list.isEmpty() == true);
}

// Тест вставки перед первым элементом
BOOST_AUTO_TEST_CASE(InsertBeforeFirstElementTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    // Вставляем новый элемент перед первым элементом
    list.insertBefore("value1", "new_first");
    BOOST_TEST(list.getHead()->getData() == "new_first");  // Голова должна измениться
    BOOST_TEST(list.getHead()->getNext()->getData() == "value1");  // Старая голова теперь второй элемент
}

// Тест вставки после последнего элемента
BOOST_AUTO_TEST_CASE(InsertAfterLastElementTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    // Вставляем новый элемент после последнего элемента
    list.insertAfter("value2", "new_last");
    BOOST_TEST(list.getTail()->getData() == "new_last");  // Хвост должен обновиться
}

// Тест удаления несуществующих элементов
BOOST_AUTO_TEST_CASE(DeleteNonExistentElementsTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    
    // Попытки удалить несуществующие элементы не должны вызывать ошибок
    BOOST_CHECK_NO_THROW(list.deleteBefore("nonexistent"));
    BOOST_CHECK_NO_THROW(list.deleteAfter("nonexistent"));
    BOOST_CHECK_NO_THROW(list.deleteByValue("nonexistent"));
    
    // Список не должен измениться
    BOOST_TEST(list.getHead()->getData() == "value1");
    BOOST_TEST(list.getTail()->getData() == "value2");
}

// Тест обратного вывода списка (проверка что не падает)
BOOST_AUTO_TEST_CASE(ReversePrintTest) {
    SinglyLinkedList list("test_sll");
    list.pushBack("value1");
    list.pushBack("value2");
    list.pushBack("value3");
    
    // Проверяем что метод обратного вывода не вызывает ошибок
    BOOST_CHECK_NO_THROW(list.printReverse());
}

// Тест работы с большим количеством элементов
BOOST_AUTO_TEST_CASE(MassiveOperationsTest) {
    SinglyLinkedList list("massive_sll");
    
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

// Тест методов доступа к узлам
BOOST_AUTO_TEST_CASE(NodeGettersTest) {
    SinglyLinkedList list("node_test");
    list.pushBack("value1");
    list.pushBack("value2");
    
    SLLNode* head = list.getHead();
    BOOST_TEST(head->getData() == "value1");  // Проверяем данные головы
    BOOST_TEST(head->getNext()->getData() == "value2");  // Проверяем следующий элемент
    
    SLLNode* tail = list.getTail();
    BOOST_TEST(tail->getData() == "value2");  // Проверяем данные хвоста
    BOOST_TEST(tail->getNext() == nullptr);  // У хвоста не должно быть следующего элемента
}

BOOST_AUTO_TEST_SUITE_END()
