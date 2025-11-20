#include <boost/test/unit_test.hpp>
#include "../Database.h"
#include "../Command_parser.h"
#include <sstream>
#include <fstream>

struct CommandParserFixture {
    Database db;
    
    CommandParserFixture() {
        databaseInit(&db);  // Инициализация базы данных перед каждым тестом
    }
    
    ~CommandParserFixture() {
        databaseCleanup(&db);  // Очистка базы данных после каждого теста
    }
};

BOOST_FIXTURE_TEST_SUITE(CommandParserTests, CommandParserFixture)

// Тест создания массива через парсер команд
BOOST_AUTO_TEST_CASE(CreateArrayTest) {
    std::string command = "CREATE ARRAY myarray";
    processCommand(&db, command);  // Обрабатываем команду создания
    
    Array* arr = databaseFindArray(&db, "myarray");
    BOOST_TEST(arr != nullptr);              // Массив должен быть создан
    BOOST_TEST(arr->getName() == "myarray"); // Имя должно совпадать
}

// Тест операций с массивом через парсер команд
BOOST_AUTO_TEST_CASE(ArrayOperationsTest) {
    processCommand(&db, "CREATE ARRAY myarray");  // Создаем массив
    
    // Выполняем операции с массивом через команды
    processCommand(&db, "MPUSH myarray value1");
    processCommand(&db, "MPUSH myarray value2");
    
    Array* arr = databaseFindArray(&db, "myarray");
    BOOST_TEST(arr->length() == 2);      // Должно быть 2 элемента
    BOOST_TEST(arr->get(0) == "value1"); // Первый элемент
    BOOST_TEST(arr->get(1) == "value2"); // Второй элемент
}

// Тест всех операций с массивом
BOOST_AUTO_TEST_CASE(ArrayAllOperationsTest) {
    processCommand(&db, "CREATE ARRAY test_arr");
    
    // Тестируем MPUSH
    processCommand(&db, "MPUSH test_arr first");
    processCommand(&db, "MPUSH test_arr second");
    
    // Тестируем MINSERT
    processCommand(&db, "MINSERT test_arr 0 inserted_at_0");
    processCommand(&db, "MINSERT test_arr 2 inserted_at_2");
    
    // Тестируем MGET
    processCommand(&db, "MGET test_arr 0");
    processCommand(&db, "MGET test_arr 1");
    
    // Тестируем MREPLACE
    processCommand(&db, "MREPLACE test_arr 1 replaced");
    
    // Тестируем MLENGTH
    processCommand(&db, "MLENGTH test_arr");
    
    // Тестируем MDEL
    processCommand(&db, "MDEL test_arr 1");
    processCommand(&db, "MLENGTH test_arr"); // Проверяем новую длину
    
    Array* arr = databaseFindArray(&db, "test_arr");
    BOOST_TEST(arr->length() == 3); // После операций должно быть 3 элемента
}

// Тест граничных случаев для массива
BOOST_AUTO_TEST_CASE(ArrayEdgeCasesTest) {
    processCommand(&db, "CREATE ARRAY edge_arr");
    
    // Тестируем неверные индексы
    processCommand(&db, "MGET edge_arr -1");      // Отрицательный индекс
    processCommand(&db, "MGET edge_arr 100");     // Слишком большой индекс
    processCommand(&db, "MDEL edge_arr 0");       // Удаление из пустого массива
    processCommand(&db, "MINSERT edge_arr 5 val"); // Вставка в несуществующую позицию
    
    // Добавляем элемент и тестируем граничные операции
    processCommand(&db, "MPUSH edge_arr only_value");
    processCommand(&db, "MGET edge_arr 0");       // Корректный доступ
    processCommand(&db, "MDEL edge_arr 0");       // Удаление единственного элемента
    processCommand(&db, "MLENGTH edge_arr");      // Проверка длины пустого массива
}

// Тест создания стека через парсер команд
BOOST_AUTO_TEST_CASE(CreateStackTest) {
    processCommand(&db, "CREATE STACK mystack");  // Создаем стек
    
    Stack* stack = databaseFindStack(&db, "mystack");
    BOOST_TEST(stack != nullptr);              // Стек должен быть создан
    BOOST_TEST(stack->getName() == "mystack"); // Имя должно совпадать
}

// Тест операций со стеком через парсер команд
BOOST_AUTO_TEST_CASE(StackOperationsTest) {
    processCommand(&db, "CREATE STACK mystack");  // Создаем стек
    processCommand(&db, "SPUSH mystack value1");  // Добавляем элементы
    processCommand(&db, "SPUSH mystack value2");
    
    Stack* stack = databaseFindStack(&db, "mystack");
    BOOST_TEST(stack->getSize() == 2);      // Размер должен быть 2
    BOOST_TEST(stack->peek() == "value2");  // Верхний элемент (LIFO)
}

// Тест всех операций со стеком
BOOST_AUTO_TEST_CASE(StackAllOperationsTest) {
    processCommand(&db, "CREATE STACK test_stack");
    
    // Тестируем SPUSH и SPEEK
    processCommand(&db, "SPUSH test_stack first");
    processCommand(&db, "SPEEK test_stack");
    processCommand(&db, "SPUSH test_stack second");
    processCommand(&db, "SPEEK test_stack");
    
    // Тестируем SPOP
    processCommand(&db, "SPOP test_stack");
    processCommand(&db, "SPEEK test_stack"); // Должен остаться первый элемент
    
    Stack* stack = databaseFindStack(&db, "test_stack");
    BOOST_TEST(stack->getSize() == 1);
    BOOST_TEST(stack->peek() == "first");
}

// Тест операций с пустым стеком
BOOST_AUTO_TEST_CASE(StackEmptyOperationsTest) {
    processCommand(&db, "CREATE STACK empty_stack");
    
    // Операции с пустым стеком не должны падать
    BOOST_CHECK_NO_THROW(processCommand(&db, "SPOP empty_stack"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "SPEEK empty_stack"));
}

// Тест создания дерева через парсер команд
BOOST_AUTO_TEST_CASE(CreateTreeTest) {
    processCommand(&db, "CREATE TREE mytree");  // Создаем дерево
    
    AVLTree* tree = databaseFindTree(&db, "mytree");
    BOOST_TEST(tree != nullptr);              // Дерево должно быть создано
    BOOST_TEST(tree->getName() == "mytree");  // Имя должно совпадать
}

// Тест операций с деревом через парсер команд
BOOST_AUTO_TEST_CASE(TreeOperationsTest) {
    processCommand(&db, "CREATE TREE mytree");  // Создаем дерево
    processCommand(&db, "TINSERT mytree 50");   // Добавляем элементы
    processCommand(&db, "TINSERT mytree 30");
    
    AVLTree* tree = databaseFindTree(&db, "mytree");
    BOOST_TEST(tree->countElements() == 2);  // Должно быть 2 элемента
    BOOST_TEST(tree->search(50) != nullptr); // Первый элемент должен находиться
    BOOST_TEST(tree->search(30) != nullptr); // Второй элемент должен находиться
}

// Тест всех операций с деревом
BOOST_AUTO_TEST_CASE(TreeAllOperationsTest) {
    processCommand(&db, "CREATE TREE test_tree");
    
    // Тестируем TINSERT
    processCommand(&db, "TINSERT test_tree 50");
    processCommand(&db, "TINSERT test_tree 30");
    processCommand(&db, "TINSERT test_tree 70");
    processCommand(&db, "TINSERT test_tree 20");
    processCommand(&db, "TINSERT test_tree 40");
    
    // Тестируем TGET (поиск)
    processCommand(&db, "TGET test_tree 50"); // Существующий
    processCommand(&db, "TGET test_tree 30"); // Существующий
    processCommand(&db, "TGET test_tree 100"); // Несуществующий
    
    // Тестируем TDEL
    processCommand(&db, "TDEL test_tree 20"); // Удаление листа
    processCommand(&db, "TDEL test_tree 30"); // Удаление узла с одним потомком
    processCommand(&db, "TDEL test_tree 50"); // Удаление корня
    
    AVLTree* tree = databaseFindTree(&db, "test_tree");
    BOOST_TEST(tree->countElements() == 2); // Должно остаться 2 элемента
}

// Тест обработки неверных команд (не должно падать)
BOOST_AUTO_TEST_CASE(InvalidCommandTest) {
    // Парсер не должен падать при неверной команде
    BOOST_CHECK_NO_THROW(processCommand(&db, "INVALID COMMAND"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE INVALID_TYPE name"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "UNKNOWN_COMMAND param1 param2"));
}

// Тест обработки пустых команд (не должно падать)
BOOST_AUTO_TEST_CASE(EmptyCommandTest) {
    BOOST_CHECK_NO_THROW(processCommand(&db, ""));      // Пустая команда
    BOOST_CHECK_NO_THROW(processCommand(&db, "   "));   // Команда из пробелов
    BOOST_CHECK_NO_THROW(processCommand(&db, "\t"));    // Команда с табуляцией
    BOOST_CHECK_NO_THROW(processCommand(&db, "\n"));    // Команда с переводом строки
}

// Тест команды HELP (не должно падать)
BOOST_AUTO_TEST_CASE(HelpCommandTest) {
    BOOST_CHECK_NO_THROW(processCommand(&db, "HELP"));  // Команда справки
}

// Тест команды EXIT (не должно падать)
BOOST_AUTO_TEST_CASE(ExitCommandTest) {
    BOOST_CHECK_NO_THROW(processCommand(&db, "EXIT"));  // Команда выхода
}

// Тест комплексных операций с массивом через команды
BOOST_AUTO_TEST_CASE(ArrayComplexOperationsTest) {
    processCommand(&db, "CREATE ARRAY complex_array");  // Создаем массив
    
    // Выполняем различные операции с массивом
    processCommand(&db, "MPUSH complex_array first");      // Добавление в конец
    processCommand(&db, "MINSERT complex_array 0 inserted"); // Вставка в начало
    processCommand(&db, "MREPLACE complex_array 1 replaced"); // Замена элемента
    processCommand(&db, "MLENGTH complex_array");          // Получение длины
    processCommand(&db, "MGET complex_array 0");           // Получение элемента
    
    Array* arr = databaseFindArray(&db, "complex_array");
    BOOST_TEST(arr->length() == 2);  // Должно быть 2 элемента после операций
}

// Тест операций с односвязным списком через команды
BOOST_AUTO_TEST_CASE(SLLOperationsTest) {
    processCommand(&db, "CREATE SLL my_sll");  // Создаем односвязный список
    
    // Выполняем различные операции со списком
    processCommand(&db, "FPUSH_FRONT my_sll front_value");  // Добавление в начало
    processCommand(&db, "FPUSH_BACK my_sll back_value");    // Добавление в конец
    processCommand(&db, "FINSERT_AFTER my_sll front_value after_value"); // Вставка после
    processCommand(&db, "FGET my_sll back_value");          // Поиск элемента
    
    SinglyLinkedList* sll = databaseFindSLL(&db, "my_sll");
    BOOST_TEST(sll->isEmpty() == false);  // Список не должен быть пустым
}

// Тест всех операций с односвязным списком
BOOST_AUTO_TEST_CASE(SLLAllOperationsTest) {
    processCommand(&db, "CREATE SLL test_sll");
    
    // Базовые операции добавления
    processCommand(&db, "FPUSH_FRONT test_sll A");
    processCommand(&db, "FPUSH_BACK test_sll C");
    
    // Операции вставки
    processCommand(&db, "FINSERT_BEFORE test_sll C B");
    processCommand(&db, "FINSERT_AFTER test_sll A A1");
    
    // Операции поиска
    processCommand(&db, "FGET test_sll A");
    processCommand(&db, "FGET test_sll B");
    processCommand(&db, "FGET test_sll C");
    processCommand(&db, "FGET test_sll NONEXISTENT");
    
    // Операции удаления
    processCommand(&db, "FDEL_FRONT test_sll");
    processCommand(&db, "FDEL_BACK test_sll");
    processCommand(&db, "FDEL_VALUE test_sll B");
    
    SinglyLinkedList* sll = databaseFindSLL(&db, "test_sll");
    BOOST_TEST(sll->isEmpty() == false);
}

// Тест операций с двусвязным списком через команды
BOOST_AUTO_TEST_CASE(DLLOperationsTest) {
    processCommand(&db, "CREATE DLL my_dll");  // Создаем двусвязный список
    
    // Выполняем различные операции со списком
    processCommand(&db, "LPUSH_FRONT my_dll front_value");  // Добавление в начало
    processCommand(&db, "LPUSH_BACK my_dll back_value");    // Добавление в конец
    processCommand(&db, "LINSERT_AFTER my_dll front_value after_value"); // Вставка после
    processCommand(&db, "LGET my_dll back_value");          // Поиск элемента
    
    DoublyLinkedList* dll = databaseFindDLL(&db, "my_dll");
    BOOST_TEST(dll->isEmpty() == false);  // Список не должен быть пустым
}

// Тест всех операций с двусвязным списком
BOOST_AUTO_TEST_CASE(DLLAllOperationsTest) {
    processCommand(&db, "CREATE DLL test_dll");
    
    // Базовые операции добавления
    processCommand(&db, "LPUSH_FRONT test_dll A");
    processCommand(&db, "LPUSH_BACK test_dll C");
    
    // Операции вставки
    processCommand(&db, "LINSERT_BEFORE test_dll C B");
    processCommand(&db, "LINSERT_AFTER test_dll A A1");
    
    // Операции поиска
    processCommand(&db, "LGET test_dll A");
    processCommand(&db, "LGET test_dll B");
    processCommand(&db, "LGET test_dll C");
    processCommand(&db, "LGET test_dll NONEXISTENT");
    
    // Операции удаления
    processCommand(&db, "LDEL_FRONT test_dll");
    processCommand(&db, "LDEL_BACK test_dll");
    processCommand(&db, "LDEL_VALUE test_dll B");
    processCommand(&db, "LDEL_BEFORE test_dll C");
    processCommand(&db, "LDEL_AFTER test_dll A1");
    
    DoublyLinkedList* dll = databaseFindDLL(&db, "test_dll");
    BOOST_TEST(dll->isEmpty() == false);
}

// Тест операций с очередью через команды
BOOST_AUTO_TEST_CASE(QueueOperationsTest) {
    processCommand(&db, "CREATE QUEUE my_queue");  // Создаем очередь
    
    // Выполняем различные операции с очередью
    processCommand(&db, "QPUSH my_queue first");   // Добавление в очередь
    processCommand(&db, "QPUSH my_queue second");
    processCommand(&db, "QPEEK my_queue");         // Просмотр первого элемента
    processCommand(&db, "QPOP my_queue");          // Извлечение первого элемента
    
    Queue* queue = databaseFindQueue(&db, "my_queue");
    BOOST_TEST(queue->getSize() == 1);          // Должен остаться один элемент
    BOOST_TEST(queue->peek() == "second");      // Первый элемент должен быть "second" (FIFO)
}

// Тест всех операций с очередью
BOOST_AUTO_TEST_CASE(QueueAllOperationsTest) {
    processCommand(&db, "CREATE QUEUE test_queue");
    
    // Добавляем элементы
    processCommand(&db, "QPUSH test_queue first");
    processCommand(&db, "QPUSH test_queue second");
    processCommand(&db, "QPUSH test_queue third");
    
    // Просматриваем и извлекаем
    processCommand(&db, "QPEEK test_queue");
    processCommand(&db, "QPOP test_queue");
    processCommand(&db, "QPEEK test_queue"); // Должен быть second
    
    Queue* queue = databaseFindQueue(&db, "test_queue");
    BOOST_TEST(queue->getSize() == 2);
    BOOST_TEST(queue->peek() == "second");
}

// Тест операций с пустой очередью
BOOST_AUTO_TEST_CASE(QueueEmptyOperationsTest) {
    processCommand(&db, "CREATE QUEUE empty_queue");
    
    // Операции с пустой очередью не должны падать
    BOOST_CHECK_NO_THROW(processCommand(&db, "QPOP empty_queue"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "QPEEK empty_queue"));
}

// Тест операций с хеш-таблицей через команды
BOOST_AUTO_TEST_CASE(HashTableOperationsTest) {
    processCommand(&db, "CREATE HASH my_hash");  // Создаем хеш-таблицу
    
    // Выполняем различные операции с хеш-таблицей
    processCommand(&db, "HINSERT my_hash key1 value1");  // Вставка пары
    processCommand(&db, "HINSERT my_hash key2 value2");
    processCommand(&db, "HGET my_hash key1");            // Получение значения
    processCommand(&db, "HSIZE my_hash");                // Получение размера
    processCommand(&db, "HDEL my_hash key1");            // Удаление пары
    
    HashTable* table = databaseFindHashTable(&db, "my_hash");
    BOOST_TEST(table->getSize() == 1);  // Должен остаться один элемент
}

// Тест всех операций с хеш-таблицей
BOOST_AUTO_TEST_CASE(HashTableAllOperationsTest) {
    processCommand(&db, "CREATE HASH test_hash");
    
    // Тестируем HINSERT
    processCommand(&db, "HINSERT test_hash key1 value1");
    processCommand(&db, "HINSERT test_hash key2 value2");
    processCommand(&db, "HINSERT test_hash key3 value3");
    
    // Тестируем HGET
    processCommand(&db, "HGET test_hash key1");
    processCommand(&db, "HGET test_hash key2");
    processCommand(&db, "HGET test_hash nonexistent"); // Несуществующий ключ
    
    // Тестируем HSIZE
    processCommand(&db, "HSIZE test_hash");
    
    // Тестируем HDEL
    processCommand(&db, "HDEL test_hash key1");
    processCommand(&db, "HDEL test_hash nonexistent"); // Несуществующий ключ
    processCommand(&db, "HSIZE test_hash"); // Проверяем новый размер
    
    HashTable* table = databaseFindHashTable(&db, "test_hash");
    BOOST_TEST(table->getSize() == 2); // Должно остаться 2 элемента
}

// Тест команд PRINT для различных структур (не должно падать)
BOOST_AUTO_TEST_CASE(PrintCommandsTest) {
    // Создаем различные структуры для тестирования вывода
    processCommand(&db, "CREATE ARRAY print_array");
    processCommand(&db, "CREATE SLL print_sll");
    processCommand(&db, "CREATE DLL print_dll");
    processCommand(&db, "CREATE STACK print_stack");
    processCommand(&db, "CREATE QUEUE print_queue");
    processCommand(&db, "CREATE TREE print_tree");
    processCommand(&db, "CREATE HASH print_hash");
    
    // Заполняем структуры данными
    processCommand(&db, "MPUSH print_array test_value");
    processCommand(&db, "FPUSH_FRONT print_sll test_value");
    processCommand(&db, "LPUSH_FRONT print_dll test_value");
    processCommand(&db, "SPUSH print_stack test_value");
    processCommand(&db, "QPUSH print_queue test_value");
    processCommand(&db, "TINSERT print_tree 50");
    processCommand(&db, "HINSERT print_hash key value");
    
    // Проверяем что команды PRINT не вызывают ошибок
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT ARRAY print_array"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT SLL print_sll"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT DLL print_dll"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT STACK print_stack"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT QUEUE print_queue"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT TREE print_tree"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT HASH print_hash"));
}

// Тест PRINT для несуществующих структур
BOOST_AUTO_TEST_CASE(PrintNonExistentStructuresTest) {
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT ARRAY nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT SLL nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT DLL nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT STACK nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT QUEUE nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT TREE nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT HASH nonexistent"));
}

// Тест операций над несуществующими структурами (не должно падать)
BOOST_AUTO_TEST_CASE(OperationsOnNonExistentStructuresTest) {
    // Операции на несуществующих структурах не должны вызывать ошибок
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH nonexistent value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MGET nonexistent 0"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MINSERT nonexistent 0 value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MDEL nonexistent 0"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MREPLACE nonexistent 0 value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MLENGTH nonexistent"));
    
    BOOST_CHECK_NO_THROW(processCommand(&db, "SPUSH nonexistent value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "SPOP nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "SPEEK nonexistent"));
    
    BOOST_CHECK_NO_THROW(processCommand(&db, "QPUSH nonexistent value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "QPOP nonexistent"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "QPEEK nonexistent"));
    
    BOOST_CHECK_NO_THROW(processCommand(&db, "TINSERT nonexistent 50"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "TDEL nonexistent 50"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "TGET nonexistent 50"));
    
    BOOST_CHECK_NO_THROW(processCommand(&db, "HINSERT nonexistent key value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "HGET nonexistent key"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "HDEL nonexistent key"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "HSIZE nonexistent"));
}

// Тест обработки неверных параметров команд (не должно падать)
BOOST_AUTO_TEST_CASE(InvalidParametersTest) {
    processCommand(&db, "CREATE ARRAY test_array");  // Создаем массив для тестирования
    
    // Неверные параметры для команд не должны вызывать ошибок
    BOOST_CHECK_NO_THROW(processCommand(&db, "MGET test_array invalid_index"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MINSERT test_array invalid_index value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MDEL test_array invalid_index"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MREPLACE test_array invalid_index value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "TINSERT test_array invalid_value"));
    
    // Тестируем неверные команды для списков
    processCommand(&db, "CREATE SLL test_sll");
    processCommand(&db, "CREATE DLL test_dll");
    
    BOOST_CHECK_NO_THROW(processCommand(&db, "FINSERT_BEFORE test_sll target value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "FINSERT_AFTER test_sll target value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "FDEL_BEFORE test_sll target"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "FDEL_AFTER test_sll target"));
    
    BOOST_CHECK_NO_THROW(processCommand(&db, "LINSERT_BEFORE test_dll target value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LINSERT_AFTER test_dll target value"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LDEL_BEFORE test_dll target"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LDEL_AFTER test_dll target"));
}

// Тест команд сохранения и загрузки (не должно падать)
BOOST_AUTO_TEST_CASE(SaveLoadCommandsTest) {
    processCommand(&db, "CREATE ARRAY save_array");  // Создаем структуру для сохранения
    processCommand(&db, "MPUSH save_array test_value");
    
    // Проверяем что команды SAVE и LOAD не вызывают ошибок
    BOOST_CHECK_NO_THROW(processCommand(&db, "SAVE test_save.db"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LOAD test_save.db"));
    
    // Удаляем тестовый файл после теста
    std::remove("test_save.db");
}

// Тест команд сериализации в разных форматах
BOOST_AUTO_TEST_CASE(SerializationCommandsTest) {
    processCommand(&db, "CREATE ARRAY serial_array");
    processCommand(&db, "MPUSH serial_array value1");
    processCommand(&db, "MPUSH serial_array value2");
    
    // Тестируем текстовую сериализацию
    BOOST_CHECK_NO_THROW(processCommand(&db, "SAVE_TEXT test_text.txt"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LOAD_TEXT test_text.txt"));
    
    // Тестируем бинарную сериализацию
    BOOST_CHECK_NO_THROW(processCommand(&db, "SAVE_BINARY test_binary.bin"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LOAD_BINARY test_binary.bin"));
    
    // Удаляем тестовые файлы после теста
    std::remove("test_text.txt");
    std::remove("test_binary.bin");
}

// Тест сериализации с несуществующими файлами
BOOST_AUTO_TEST_CASE(SerializationNonExistentFilesTest) {
    // Загрузка несуществующих файлов не должна падать
    BOOST_CHECK_NO_THROW(processCommand(&db, "LOAD_TEXT nonexistent.txt"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LOAD_BINARY nonexistent.bin"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "LOAD nonexistent.db"));
}

// Тест чувствительности к регистру команд
BOOST_AUTO_TEST_CASE(CaseSensitivityTest) {
    // Команды должны быть чувствительны к регистру (только верхний регистр)
    BOOST_CHECK_NO_THROW(processCommand(&db, "create ARRAY test")); // Не должно работать
    BOOST_CHECK_NO_THROW(processCommand(&db, "Create ARRAY test")); // Не должно работать
    BOOST_CHECK_NO_THROW(processCommand(&db, "CrEaTe ARRAY test")); // Не должно работать
    
    Array* arr = databaseFindArray(&db, "test");
    BOOST_TEST(arr == nullptr);  // Массив не должен быть создан (неверная команда)
}

// Тест создания всех типов структур
BOOST_AUTO_TEST_CASE(CreateAllStructureTypesTest) {
    // Создаем все возможные типы структур
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE ARRAY test_array"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE SLL test_sll"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE DLL test_dll"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE STACK test_stack"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE QUEUE test_queue"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE TREE test_tree"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE HASH test_hash"));
    
    // Проверяем что все структуры созданы
    BOOST_TEST(databaseFindArray(&db, "test_array") != nullptr);
    BOOST_TEST(databaseFindSLL(&db, "test_sll") != nullptr);
    BOOST_TEST(databaseFindDLL(&db, "test_dll") != nullptr);
    BOOST_TEST(databaseFindStack(&db, "test_stack") != nullptr);
    BOOST_TEST(databaseFindQueue(&db, "test_queue") != nullptr);
    BOOST_TEST(databaseFindTree(&db, "test_tree") != nullptr);
    BOOST_TEST(databaseFindHashTable(&db, "test_hash") != nullptr);
}

// Тест создания структур с одинаковыми именами
BOOST_AUTO_TEST_CASE(DuplicateStructureNamesTest) {
    processCommand(&db, "CREATE ARRAY duplicate");
    processCommand(&db, "CREATE SLL duplicate"); // Должно работать - разные типы
    
    BOOST_TEST(databaseFindArray(&db, "duplicate") != nullptr);
    BOOST_TEST(databaseFindSLL(&db, "duplicate") != nullptr);
}

// Тест частичных команд (неполные команды)
BOOST_AUTO_TEST_CASE(PartialCommandsTest) {
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE")); // Неполная команда
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE ARRAY")); // Неполная команда
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH")); // Неполная команда
    BOOST_CHECK_NO_THROW(processCommand(&db, "MGET")); // Неполная команда
    BOOST_CHECK_NO_THROW(processCommand(&db, "PRINT")); // Неполная команда
}

// Тест команд с лишними параметрами
BOOST_AUTO_TEST_CASE(ExtraParametersTest) {
    processCommand(&db, "CREATE ARRAY extra");
    
    // Команды с лишними параметрами не должны падать
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH extra value1 value2 value3"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MGET extra 0 extra_param"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MLENGTH extra extra_param"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "CREATE ARRAY extra2 extra_param"));
}

// Тест специальных символов в значениях
BOOST_AUTO_TEST_CASE(SpecialCharactersTest) {
    processCommand(&db, "CREATE ARRAY special");
    
    // Тестируем специальные символы в значениях
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH special value with spaces"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH special value\twith\ttabs"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH special value\nwith\nnewlines"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH special value_with_underscores"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH special value-with-dashes"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH special value.with.dots"));
    
    Array* arr = databaseFindArray(&db, "special");
    BOOST_TEST(arr->length() == 6); // Все значения должны быть добавлены
}

// Тест числовых значений как строк
BOOST_AUTO_TEST_CASE(NumericValuesAsStringsTest) {
    processCommand(&db, "CREATE ARRAY numbers");
    
    // Числовые значения должны обрабатываться как строки
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH numbers 123"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH numbers 45.67"));
    BOOST_CHECK_NO_THROW(processCommand(&db, "MPUSH numbers -100"));
    
    Array* arr = databaseFindArray(&db, "numbers");
    BOOST_TEST(arr->length() == 3);
    BOOST_TEST(arr->get(0) == "123");
    BOOST_TEST(arr->get(1) == "45.67");
    BOOST_TEST(arr->get(2) == "-100");
}

BOOST_AUTO_TEST_SUITE_END()
