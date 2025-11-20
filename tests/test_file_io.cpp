#include <boost/test/unit_test.hpp>
#include "../Database.h"
#include "../File_io.h"
#include <filesystem>

struct FileIOFixture {
    Database db;
    std::string test_filename = "test_database.db";
    
    FileIOFixture() {
        databaseInit(&db);  // Инициализация базы данных перед каждым тестом
    }
    
    ~FileIOFixture() {
        databaseCleanup(&db);  // Очистка базы данных после каждого теста
        // Удаляем тестовый файл если он существует
        std::filesystem::remove(test_filename);
    }
};

BOOST_FIXTURE_TEST_SUITE(FileIOTests, FileIOFixture)

// Тест сохранения и загрузки массива
BOOST_AUTO_TEST_CASE(SaveLoadArrayTest) {
    // Создаем и заполняем массив тестовыми данными
    Array* arr = new Array("test_array");
    arr->pushBack("value1");
    arr->pushBack("value2");
    arr->pushBack("value3");
    databaseAddArray(&db, arr);
    
    // Сохраняем базу данных в файл
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    // Создаем новую базу для загрузки
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    // Проверяем что массив корректно загрузился
    Array* loaded_arr = databaseFindArray(&new_db, "test_array");
    BOOST_TEST(loaded_arr != nullptr);              // Массив должен быть загружен
    BOOST_TEST(loaded_arr->length() == 3);          // Должно быть 3 элемента
    BOOST_TEST(loaded_arr->get(0) == "value1");     // Первый элемент
    BOOST_TEST(loaded_arr->get(1) == "value2");     // Второй элемент
    BOOST_TEST(loaded_arr->get(2) == "value3");     // Третий элемент
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

// Тест сохранения и загрузки стека
BOOST_AUTO_TEST_CASE(SaveLoadStackTest) {
    // Создаем и заполняем стек тестовыми данными
    Stack* stack = new Stack("test_stack");
    stack->push("value1");
    stack->push("value2");
    databaseAddStack(&db, stack);
    
    // Сохраняем и загружаем базу
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    // Проверяем что стек корректно загрузился (сохраняется порядок LIFO)
    Stack* loaded_stack = databaseFindStack(&new_db, "test_stack");
    BOOST_TEST(loaded_stack != nullptr);            // Стек должен быть загружен
    BOOST_TEST(loaded_stack->getSize() == 2);       // Должно быть 2 элемента
    BOOST_TEST(loaded_stack->pop() == "value2");    // Верхний элемент (LIFO)
    BOOST_TEST(loaded_stack->pop() == "value1");    // Следующий элемент
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

// Тест сохранения и загрузки дерева
BOOST_AUTO_TEST_CASE(SaveLoadTreeTest) {
    // Создаем и заполняем AVL дерево тестовыми данными
    AVLTree* tree = new AVLTree("test_tree");
    tree->insert(50);
    tree->insert(30);
    tree->insert(70);
    databaseAddTree(&db, tree);
    
    // Сохраняем и загружаем базу
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    // Проверяем что дерево корректно загрузилось
    AVLTree* loaded_tree = databaseFindTree(&new_db, "test_tree");
    BOOST_TEST(loaded_tree != nullptr);             // Дерево должно быть загружено
    BOOST_TEST(loaded_tree->countElements() == 3);  // Должно быть 3 элемента
    BOOST_TEST(loaded_tree->search(50) != nullptr); // Корневой элемент
    BOOST_TEST(loaded_tree->search(30) != nullptr); // Левый потомок
    BOOST_TEST(loaded_tree->search(70) != nullptr); // Правый потомок
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

// Тест загрузки из несуществующего файла
BOOST_AUTO_TEST_CASE(LoadNonExistentFileTest) {
    // Попытка загрузить из несуществующего файла должна вернуть false
    BOOST_TEST(loadDatabaseFromFile(&db, "non_existent_file.db") == false);
}

// Тест сохранения пустой базы данных
BOOST_AUTO_TEST_CASE(SaveEmptyDatabaseTest) {
    // Сохраняем пустую базу данных
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    // Проверяем что загруженная база тоже пустая
    BOOST_TEST(new_db.arraysSize == 0);
    BOOST_TEST(new_db.sllSize == 0);
    BOOST_TEST(new_db.dllSize == 0);
    BOOST_TEST(new_db.stacksSize == 0);
    BOOST_TEST(new_db.queuesSize == 0);
    BOOST_TEST(new_db.treesSize == 0);
    BOOST_TEST(new_db.hashTablesSize == 0);
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

// Тест сохранения и загрузки всех типов структур
BOOST_AUTO_TEST_CASE(SaveLoadAllStructuresTest) {
    // Создаем по одному экземпляру каждой структуры данных
    Array* arr = new Array("test_array");
    arr->pushBack("arr_value1");
    arr->pushBack("arr_value2");
    
    SinglyLinkedList* sll = new SinglyLinkedList("test_sll");
    sll->pushBack("sll_value1");
    sll->pushBack("sll_value2");
    
    DoublyLinkedList* dll = new DoublyLinkedList("test_dll");
    dll->pushBack("dll_value1");
    dll->pushBack("dll_value2");
    
    Stack* stack = new Stack("test_stack");
    stack->push("stack_value1");
    stack->push("stack_value2");
    
    Queue* queue = new Queue("test_queue");
    queue->push("queue_value1");
    queue->push("queue_value2");
    
    AVLTree* tree = new AVLTree("test_tree");
    tree->insert(10);
    tree->insert(20);
    tree->insert(30);
    
    HashTable* table = new HashTable("test_hash");
    table->insert("key1", "hash_value1");
    table->insert("key2", "hash_value2");
    
    // Добавляем все структуры в базу данных
    databaseAddArray(&db, arr);
    databaseAddSLL(&db, sll);
    databaseAddDLL(&db, dll);
    databaseAddStack(&db, stack);
    databaseAddQueue(&db, queue);
    databaseAddTree(&db, tree);
    databaseAddHashTable(&db, table);
    
    // Сохраняем базу со всеми структурами
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    // Загружаем в новую базу
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    // Проверяем что все структуры корректно загрузились
    Array* loaded_arr = databaseFindArray(&new_db, "test_array");
    BOOST_TEST(loaded_arr != nullptr);
    BOOST_TEST(loaded_arr->length() == 2);
    
    SinglyLinkedList* loaded_sll = databaseFindSLL(&new_db, "test_sll");
    BOOST_TEST(loaded_sll != nullptr);
    BOOST_TEST(loaded_sll->getHead() != nullptr);
    
    DoublyLinkedList* loaded_dll = databaseFindDLL(&new_db, "test_dll");
    BOOST_TEST(loaded_dll != nullptr);
    BOOST_TEST(loaded_dll->getHead() != nullptr);
    
    Stack* loaded_stack = databaseFindStack(&new_db, "test_stack");
    BOOST_TEST(loaded_stack != nullptr);
    BOOST_TEST(loaded_stack->getSize() == 2);
    
    Queue* loaded_queue = databaseFindQueue(&new_db, "test_queue");
    BOOST_TEST(loaded_queue != nullptr);
    BOOST_TEST(loaded_queue->getSize() == 2);
    
    AVLTree* loaded_tree = databaseFindTree(&new_db, "test_tree");
    BOOST_TEST(loaded_tree != nullptr);
    BOOST_TEST(loaded_tree->countElements() == 3);
    
    HashTable* loaded_table = databaseFindHashTable(&new_db, "test_hash");
    BOOST_TEST(loaded_table != nullptr);
    BOOST_TEST(loaded_table->getSize() == 2);
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

// Тест сохранения и загрузки сложных структур с большим количеством данных
BOOST_AUTO_TEST_CASE(SaveLoadComplexStructuresTest) {
    // Создаем сложные структуры с большим количеством данных
    Array* arr = new Array("complex_array");
    for(int i = 0; i < 100; i++) {
        arr->pushBack("value" + std::to_string(i));  // 100 элементов
    }
    
    AVLTree* tree = new AVLTree("complex_tree");
    for(int i = 0; i < 50; i++) {
        tree->insert(i * 2);  // 50 элементов
    }
    
    HashTable* table = new HashTable("complex_hash");
    for(int i = 0; i < 50; i++) {
        table->insert("key" + std::to_string(i), "value" + std::to_string(i));  // 50 пар
    }
    
    databaseAddArray(&db, arr);
    databaseAddTree(&db, tree);
    databaseAddHashTable(&db, table);
    
    // Сохраняем и загружаем базу
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    // Проверяем что сложные структуры корректно загрузились
    Array* loaded_arr = databaseFindArray(&new_db, "complex_array");
    BOOST_TEST(loaded_arr != nullptr);
    BOOST_TEST(loaded_arr->length() == 100);              // Все 100 элементов
    BOOST_TEST(loaded_arr->get(99) == "value99");         // Последний элемент
    
    AVLTree* loaded_tree = databaseFindTree(&new_db, "complex_tree");
    BOOST_TEST(loaded_tree != nullptr);
    BOOST_TEST(loaded_tree->countElements() == 50);       // Все 50 элементов
    BOOST_TEST(loaded_tree->search(98) != nullptr);       // Проверка элемента (49 * 2)
    
    HashTable* loaded_table = databaseFindHashTable(&new_db, "complex_hash");
    BOOST_TEST(loaded_table != nullptr);
    BOOST_TEST(loaded_table->getSize() == 50);            // Все 50 пар
    
    std::string value;
    BOOST_TEST(loaded_table->search("key49", value) == true);  // Проверка последней пары
    BOOST_TEST(value == "value49");
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

// Тест перезаписи базы данных при загрузке
BOOST_AUTO_TEST_CASE(LoadOverwriteTest) {
    // Создаем начальную базу с одним массивом
    Array* arr1 = new Array("initial_array");
    arr1->pushBack("initial_value");
    databaseAddArray(&db, arr1);
    
    // Сохраняем начальную базу
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);
    
    // Добавляем новый массив в текущую базу
    Array* arr2 = new Array("new_array");
    arr2->pushBack("new_value");
    databaseAddArray(&db, arr2);
    
    // Загружаем сохраненную базу (должно очистить текущую и загрузить сохраненную)
    BOOST_TEST(loadDatabaseFromFile(&db, test_filename) == true);
    
    // Проверяем что загрузилась исходная база
    Array* loaded_initial = databaseFindArray(&db, "initial_array");
    Array* loaded_new = databaseFindArray(&db, "new_array");
    
    BOOST_TEST(loaded_initial != nullptr);  // Исходный массив должен быть
    BOOST_TEST(loaded_new == nullptr);      // Новый массив должен быть удален при загрузке
}

// Тест работы с невалидными именами файлов
BOOST_AUTO_TEST_CASE(InvalidFilenameTest) {
    // Попытка сохранить в невалидный путь должна вернуть false
    BOOST_TEST(saveDatabaseToFile(&db, "/invalid/path/database.db") == false);
    
    // Попытка загрузить из невалидного пути должна вернуть false
    BOOST_TEST(loadDatabaseFromFile(&db, "/invalid/path/database.db") == false);
}

// Тест многократного сохранения и загрузки
BOOST_AUTO_TEST_CASE(SaveLoadMultipleTimesTest) {
    Array* arr = new Array("multi_save_array");
    arr->pushBack("first_value");
    databaseAddArray(&db, arr);
    
    // Сохраняем несколько раз с разными состояниями
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);  // Состояние 1
    
    arr->pushBack("second_value");
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);  // Состояние 2
    
    arr->pushBack("third_value");
    BOOST_TEST(saveDatabaseToFile(&db, test_filename) == true);  // Состояние 3
    
    // Загружаем и проверяем последнее состояние
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(loadDatabaseFromFile(&new_db, test_filename) == true);
    
    Array* loaded_arr = databaseFindArray(&new_db, "multi_save_array");
    BOOST_TEST(loaded_arr != nullptr);
    BOOST_TEST(loaded_arr->length() == 3);  // Должны быть все 3 элемента
    
    databaseCleanup(&new_db);  // Очищаем временную базу
}

BOOST_AUTO_TEST_SUITE_END()
