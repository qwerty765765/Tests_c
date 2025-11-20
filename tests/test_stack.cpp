#include <boost/test/unit_test.hpp>
#include "../Stack.h"

BOOST_AUTO_TEST_SUITE(StackTests)

// Тест конструктора и начального состояния стека
BOOST_AUTO_TEST_CASE(ConstructorTest) {
    Stack stack("test_stack");
    BOOST_TEST(stack.getName() == "test_stack");
    BOOST_TEST(stack.isEmpty() == true);  // Новый стек должен быть пустым
    BOOST_TEST(stack.getSize() == 0);     // Размер должен быть 0
}

// Тест основных операций со стеком (push/pop/peek)
BOOST_AUTO_TEST_CASE(PushPopTest) {
    Stack stack("test_stack");
    
    // Добавляем первый элемент
    stack.push("value1");
    BOOST_TEST(stack.isEmpty() == false);  // Стек больше не пустой
    BOOST_TEST(stack.getSize() == 1);      // Размер должен быть 1
    BOOST_TEST(stack.peek() == "value1");  // Верхний элемент должен быть "value1"
    
    // Добавляем второй элемент
    stack.push("value2");
    BOOST_TEST(stack.getSize() == 2);      // Размер должен быть 2
    BOOST_TEST(stack.peek() == "value2");  // Верхний элемент должен быть "value2" (LIFO)
    
    // Извлекаем верхний элемент
    std::string value = stack.pop();
    BOOST_TEST(value == "value2");         // Извлеченный элемент должен быть "value2"
    BOOST_TEST(stack.getSize() == 1);      // Размер должен уменьшиться до 1
    BOOST_TEST(stack.peek() == "value1");  // Теперь верхний элемент "value1"
}

// Тест извлечения из пустого стека
BOOST_AUTO_TEST_CASE(PopEmptyTest) {
    Stack stack("test_stack");
    // Попытка извлечь из пустого стека должна выбрасывать исключение
    BOOST_CHECK_THROW(stack.pop(), std::runtime_error);
}

// Тест просмотра верхнего элемента пустого стека
BOOST_AUTO_TEST_CASE(PeekEmptyTest) {
    Stack stack("test_stack");
    // Попытка посмотреть верхний элемент пустого стека должна выбрасывать исключение
    BOOST_CHECK_THROW(stack.peek(), std::runtime_error);
}

// Тест множественных операций со стеком
BOOST_AUTO_TEST_CASE(MultipleOperationsTest) {
    Stack stack("test_stack");
    
    // Добавляем 10 элементов
    for(int i = 0; i < 10; i++) {
        stack.push("value" + std::to_string(i));
    }
    
    BOOST_TEST(stack.getSize() == 10);  // Размер должен быть 10
    
    // Извлекаем все элементы в обратном порядке (LIFO)
    for(int i = 9; i >= 0; i--) {
        BOOST_TEST(stack.pop() == "value" + std::to_string(i));
    }
    
    BOOST_TEST(stack.isEmpty() == true);  // Стек должен быть пустым
}

// Тест методов доступа к узлам стека
BOOST_AUTO_TEST_CASE(StackNodeGettersTest) {
    StackNode node1("value1");
    StackNode node2("value2", &node1);  // node2 указывает на node1
    
    BOOST_TEST(node1.getData() == "value1");    // Данные первого узла
    BOOST_TEST(node1.getNext() == nullptr);     // У первого узла нет следующего
    
    BOOST_TEST(node2.getData() == "value2");    // Данные второго узла
    BOOST_TEST(node2.getNext() == &node1);      // Второй узел указывает на первый
}

// Тест работы стека с большим количеством элементов
BOOST_AUTO_TEST_CASE(StackMassiveOperationsTest) {
    Stack stack("massive_stack");
    
    // Добавляем 1000 элементов для тестирования производительности
    for(int i = 0; i < 1000; i++) {
        stack.push("value" + std::to_string(i));
    }
    
    BOOST_TEST(stack.getSize() == 1000);        // Размер должен быть 1000
    BOOST_TEST(stack.peek() == "value999");     // Верхний элемент должен быть последним добавленным
    
    // Извлекаем все элементы в обратном порядке
    for(int i = 999; i >= 0; i--) {
        BOOST_TEST(stack.pop() == "value" + std::to_string(i));
    }
    
    BOOST_TEST(stack.isEmpty() == true);  // Стек должен быть пустым
}

// Тест очистки стека
BOOST_AUTO_TEST_CASE(StackCleanupTest) {
    Stack stack("cleanup_test");
    stack.push("value1");
    stack.push("value2");
    stack.push("value3");
    
    BOOST_TEST(stack.isEmpty() == false);  // Проверяем что стек не пустой
    BOOST_TEST(stack.getSize() == 3);      // Проверяем размер
    
    stack.cleanup();  // Очищаем стек
    
    BOOST_TEST(stack.isEmpty() == true);  // Стек должен быть пустым
    BOOST_TEST(stack.getSize() == 0);     // Размер должен быть 0
}

// Тест повторного использования стека после очистки
BOOST_AUTO_TEST_CASE(StackReuseAfterCleanupTest) {
    Stack stack("reuse_test");
    stack.push("value1");
    stack.cleanup();  // Очищаем стек
    
    // После очистки можно снова использовать стек
    stack.push("new_value");
    BOOST_TEST(stack.getSize() == 1);      // Размер должен быть 1
    BOOST_TEST(stack.peek() == "new_value");  // Верхний элемент должен быть новым
}

// Тест метода вывода стека (проверка что не падает)
BOOST_AUTO_TEST_CASE(StackPrintTest) {
    Stack stack("print_test");
    stack.push("value1");
    stack.push("value2");
    
    // Проверяем что метод печати не вызывает ошибок
    BOOST_CHECK_NO_THROW(stack.print());
}

// Тест получения верхнего элемента стека
BOOST_AUTO_TEST_CASE(StackGetTopTest) {
    Stack stack("top_test");
    BOOST_TEST(stack.getTop() == nullptr);  // В пустом стеке верхний элемент nullptr
    
    stack.push("value1");
    BOOST_TEST(stack.getTop() != nullptr);  // В непустом стеке верхний элемент не nullptr
    BOOST_TEST(stack.getTop()->getData() == "value1");  // Данные верхнего элемента
    
    stack.push("value2");
    BOOST_TEST(stack.getTop()->getData() == "value2");  // Верхний элемент обновился
    
    stack.pop();
    BOOST_TEST(stack.getTop()->getData() == "value1");  // Верхний элемент вернулся к предыдущему
}

// Тест поведения LIFO (Last-In-First-Out)
BOOST_AUTO_TEST_CASE(StackLIFOTest) {
    Stack stack("lifo_test");
    
    // Добавляем элементы в определенном порядке
    stack.push("first");
    stack.push("second");
    stack.push("third");
    
    // Извлекаем в обратном порядке (LIFO)
    BOOST_TEST(stack.pop() == "third");   // Последний добавленный - первый извлеченный
    BOOST_TEST(stack.pop() == "second");  // Второй извлеченный
    BOOST_TEST(stack.pop() == "first");   // Первый добавленный - последний извлеченный
    
    BOOST_TEST(stack.isEmpty() == true);  // Стек должен быть пустым
}

BOOST_AUTO_TEST_SUITE_END()
