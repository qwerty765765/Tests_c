#include <boost/test/unit_test.hpp>
#include "../Queue.h"

BOOST_AUTO_TEST_SUITE(QueueTests)

// Тест конструктора и начального состояния очереди
BOOST_AUTO_TEST_CASE(ConstructorTest) {
    Queue queue("test_queue");
    BOOST_TEST(queue.getName() == "test_queue");
    BOOST_TEST(queue.isEmpty() == true);  // Новая очередь должна быть пустой
    BOOST_TEST(queue.getSize() == 0);     // Размер должен быть 0
}

// Тест основных операций с очередью (push/pop/peek)
BOOST_AUTO_TEST_CASE(PushPopTest) {
    Queue queue("test_queue");
    
    // Добавляем первый элемент
    queue.push("value1");
    BOOST_TEST(queue.isEmpty() == false);  // Очередь больше не пустая
    BOOST_TEST(queue.getSize() == 1);      // Размер должен быть 1
    BOOST_TEST(queue.peek() == "value1");  // Первый элемент должен быть "value1"
    
    // Добавляем второй элемент
    queue.push("value2");
    BOOST_TEST(queue.getSize() == 2);      // Размер должен быть 2
    BOOST_TEST(queue.peek() == "value1");  // Первый элемент остался "value1" (FIFO)
    
    // Извлекаем первый элемент
    std::string value = queue.pop();
    BOOST_TEST(value == "value1");         // Извлеченный элемент должен быть "value1"
    BOOST_TEST(queue.getSize() == 1);      // Размер должен уменьшиться до 1
    BOOST_TEST(queue.peek() == "value2");  // Теперь первый элемент "value2"
}

// Тест извлечения из пустой очереди
BOOST_AUTO_TEST_CASE(PopEmptyTest) {
    Queue queue("test_queue");
    // Попытка извлечь из пустой очереди должна выбрасывать исключение
    BOOST_CHECK_THROW(queue.pop(), std::runtime_error);
}

// Тест просмотра первого элемента пустой очереди
BOOST_AUTO_TEST_CASE(PeekEmptyTest) {
    Queue queue("test_queue");
    // Попытка посмотреть первый элемент пустой очереди должна выбрасывать исключение
    BOOST_CHECK_THROW(queue.peek(), std::runtime_error);
}

// Тест поведения FIFO (First-In-First-Out)
BOOST_AUTO_TEST_CASE(FIFOTest) {
    Queue queue("test_queue");
    
    // Добавляем элементы в определенном порядке
    queue.push("first");
    queue.push("second");
    queue.push("third");
    
    // Извлекаем в том же порядке (FIFO)
    BOOST_TEST(queue.pop() == "first");   // Первый добавленный - первый извлеченный
    BOOST_TEST(queue.pop() == "second");  // Второй добавленный - второй извлеченный
    BOOST_TEST(queue.pop() == "third");   // Третий добавленный - третий извлеченный
    
    BOOST_TEST(queue.isEmpty() == true);  // Очередь должна быть пустой
}

// Тест методов доступа к узлам очереди
BOOST_AUTO_TEST_CASE(QueueNodeGettersTest) {
    QueueNode node1("value1");
    QueueNode node2("value2", &node1);  // node2 указывает на node1
    
    BOOST_TEST(node1.getData() == "value1");    // Данные первого узла
    BOOST_TEST(node1.getNext() == nullptr);     // У первого узла нет следующего
    
    BOOST_TEST(node2.getData() == "value2");    // Данные второго узла
    BOOST_TEST(node2.getNext() == &node1);      // Второй узел указывает на первый
}

// Тест работы очереди с большим количеством элементов
BOOST_AUTO_TEST_CASE(QueueMassiveOperationsTest) {
    Queue queue("massive_queue");
    
    // Добавляем 1000 элементов для тестирования производительности
    for(int i = 0; i < 1000; i++) {
        queue.push("value" + std::to_string(i));
    }
    
    BOOST_TEST(queue.getSize() == 1000);        // Размер должен быть 1000
    BOOST_TEST(queue.peek() == "value0");       // Первый элемент должен быть первым добавленным
    
    // Извлекаем все элементы в том же порядке (FIFO)
    for(int i = 0; i < 1000; i++) {
        BOOST_TEST(queue.pop() == "value" + std::to_string(i));
    }
    
    BOOST_TEST(queue.isEmpty() == true);  // Очередь должна быть пустой
}

// Тест очистки очереди
BOOST_AUTO_TEST_CASE(QueueCleanupTest) {
    Queue queue("cleanup_test");
    queue.push("value1");
    queue.push("value2");
    queue.push("value3");
    
    BOOST_TEST(queue.isEmpty() == false);  // Проверяем что очередь не пустая
    BOOST_TEST(queue.getSize() == 3);      // Проверяем размер
    
    queue.cleanup();  // Очищаем очередь
    
    BOOST_TEST(queue.isEmpty() == true);  // Очередь должна быть пустой
    BOOST_TEST(queue.getSize() == 0);     // Размер должен быть 0
}

// Тест повторного использования очереди после очистки
BOOST_AUTO_TEST_CASE(QueueReuseAfterCleanupTest) {
    Queue queue("reuse_test");
    queue.push("value1");
    queue.cleanup();  // Очищаем очередь
    
    // После очистки можно снова использовать очередь
    queue.push("new_value");
    BOOST_TEST(queue.getSize() == 1);      // Размер должен быть 1
    BOOST_TEST(queue.peek() == "new_value");  // Первый элемент должен быть новым
}

// Тест метода вывода очереди (проверка что не падает)
BOOST_AUTO_TEST_CASE(QueuePrintTest) {
    Queue queue("print_test");
    queue.push("value1");
    queue.push("value2");
    
    // Проверяем что метод печати не вызывает ошибок
    BOOST_CHECK_NO_THROW(queue.print());
}

// Тест получения front и rear элементов очереди
BOOST_AUTO_TEST_CASE(QueueGetFrontRearTest) {
    Queue queue("front_rear_test");
    BOOST_TEST(queue.getFront() == nullptr);  // В пустой очереди front nullptr
    BOOST_TEST(queue.getRear() == nullptr);   // В пустой очереди rear nullptr
    
    queue.push("value1");
    BOOST_TEST(queue.getFront() != nullptr);  // В непустой очереди front не nullptr
    BOOST_TEST(queue.getRear() != nullptr);   // В непустой очереди rear не nullptr
    BOOST_TEST(queue.getFront()->getData() == "value1");  // Данные front
    BOOST_TEST(queue.getRear()->getData() == "value1");   // Данные rear (один элемент)
    
    queue.push("value2");
    BOOST_TEST(queue.getFront()->getData() == "value1");  // Front остался прежним
    BOOST_TEST(queue.getRear()->getData() == "value2");   // Rear обновился на новый элемент
    
    queue.pop();
    BOOST_TEST(queue.getFront()->getData() == "value2");  // Front обновился
    BOOST_TEST(queue.getRear()->getData() == "value2");   // Rear остался тем же (один элемент)
}

// Тест работы с одним элементом в очереди
BOOST_AUTO_TEST_CASE(QueueSingleElementTest) {
    Queue queue("single_test");
    queue.push("single");
    
    BOOST_TEST(queue.getSize() == 1);      // Размер должен быть 1
    BOOST_TEST(queue.peek() == "single");  // Единственный элемент доступен
    BOOST_TEST(queue.pop() == "single");   // Извлечение единственного элемента
    BOOST_TEST(queue.isEmpty() == true);   // Очередь должна стать пустой
    BOOST_TEST(queue.getFront() == nullptr);  // Front должен быть nullptr
    BOOST_TEST(queue.getRear() == nullptr);   // Rear должен быть nullptr
}

BOOST_AUTO_TEST_SUITE_END()
