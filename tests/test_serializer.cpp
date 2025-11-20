#include <boost/test/unit_test.hpp>
#include "../Database.h"
#include "../Serializer.h"
#include <filesystem>

struct SerializerFixture {
    Database db;
    std::string text_filename = "test_text.db";
    std::string binary_filename = "test_binary.db";
    
    SerializerFixture() {
        databaseInit(&db);
        
        // Заполняем базу тестовыми данными
        Array* arr = new Array("test_array");
        arr->pushBack("value1");
        arr->pushBack("value2");
        databaseAddArray(&db, arr);
        
        SinglyLinkedList* sll = new SinglyLinkedList("test_sll");
        sll->pushBack("sll_value1");
        sll->pushBack("sll_value2");
        databaseAddSLL(&db, sll);
        
        Stack* stack = new Stack("test_stack");
        stack->push("stack_value1");
        stack->push("stack_value2");
        databaseAddStack(&db, stack);
        
        AVLTree* tree = new AVLTree("test_tree");
        tree->insert(50);
        tree->insert(30);
        tree->insert(70);
        databaseAddTree(&db, tree);
        
        HashTable* table = new HashTable("test_hash");
        table->insert("key1", "value1");
        table->insert("key2", "value2");
        databaseAddHashTable(&db, table);
    }
    
    ~SerializerFixture() {
        databaseCleanup(&db);
        // Аккуратно удаляем файлы, если они существуют
        try {
            if (std::filesystem::exists(text_filename)) {
                std::filesystem::remove(text_filename);
            }
            if (std::filesystem::exists(binary_filename)) {
                std::filesystem::remove(binary_filename);
            }
        } catch (const std::exception& e) {
            // Игнорируем ошибки удаления файлов в тестах
        }
    }
};

BOOST_FIXTURE_TEST_SUITE(SerializerTests, SerializerFixture)

// Тест сериализации в текстовом формате
BOOST_AUTO_TEST_CASE(TextSerializationTest) {
    BOOST_TEST(Serializer::serializeDatabase(&db, text_filename, SerializationFormat::TEXT) == true);
    
    // Проверяем что файл создан
    BOOST_TEST(std::filesystem::exists(text_filename) == true);
    
    // Проверяем размер файла
    BOOST_TEST(std::filesystem::file_size(text_filename) > 0);
}

// Тест сериализации в бинарном формате
BOOST_AUTO_TEST_CASE(BinarySerializationTest) {
    BOOST_TEST(Serializer::serializeDatabase(&db, binary_filename, SerializationFormat::BINARY) == true);
    
    // Проверяем что файл создан
    BOOST_TEST(std::filesystem::exists(binary_filename) == true);
    
    // Проверяем размер файла
    BOOST_TEST(std::filesystem::file_size(binary_filename) > 0);
}

// Тест десериализации из текстового формата
BOOST_AUTO_TEST_CASE(TextDeserializationTest) {
    // Сначала сериализуем
    BOOST_TEST(Serializer::serializeDatabase(&db, text_filename, SerializationFormat::TEXT) == true);
    
    // Создаем новую базу для десериализации
    Database new_db;
    databaseInit(&new_db);
    
    // Десериализуем
    BOOST_TEST(Serializer::deserializeDatabase(&new_db, text_filename, SerializationFormat::TEXT) == true);
    
    // Проверяем что данные восстановились
    Array* loaded_arr = databaseFindArray(&new_db, "test_array");
    BOOST_TEST(loaded_arr != nullptr);
    if (loaded_arr) {
        BOOST_TEST(loaded_arr->length() == 2);
        BOOST_TEST(loaded_arr->get(0) == "value1");
    }
    
    SinglyLinkedList* loaded_sll = databaseFindSLL(&new_db, "test_sll");
    BOOST_TEST(loaded_sll != nullptr);
    if (loaded_sll) {
        BOOST_TEST(loaded_sll->getHead() != nullptr);
    }
    
    AVLTree* loaded_tree = databaseFindTree(&new_db, "test_tree");
    BOOST_TEST(loaded_tree != nullptr);
    if (loaded_tree) {
        BOOST_TEST(loaded_tree->countElements() == 3);
    }
    
    HashTable* loaded_table = databaseFindHashTable(&new_db, "test_hash");
    BOOST_TEST(loaded_table != nullptr);
    if (loaded_table) {
        BOOST_TEST(loaded_table->getSize() == 2);
    }
    
    databaseCleanup(&new_db);
}

// Тест десериализации из бинарного формата
BOOST_AUTO_TEST_CASE(BinaryDeserializationTest) {
    // Сначала сериализуем
    BOOST_TEST(Serializer::serializeDatabase(&db, binary_filename, SerializationFormat::BINARY) == true);
    
    // Создаем новую базу для десериализации
    Database new_db;
    databaseInit(&new_db);
    
    // Десериализуем
    BOOST_TEST(Serializer::deserializeDatabase(&new_db, binary_filename, SerializationFormat::BINARY) == true);
    
    // Проверяем что данные восстановились
    Array* loaded_arr = databaseFindArray(&new_db, "test_array");
    BOOST_TEST(loaded_arr != nullptr);
    if (loaded_arr) {
        BOOST_TEST(loaded_arr->length() == 2);
        BOOST_TEST(loaded_arr->get(0) == "value1");
    }
    
    SinglyLinkedList* loaded_sll = databaseFindSLL(&new_db, "test_sll");
    BOOST_TEST(loaded_sll != nullptr);
    if (loaded_sll) {
        BOOST_TEST(loaded_sll->getHead() != nullptr);
    }
    
    AVLTree* loaded_tree = databaseFindTree(&new_db, "test_tree");
    BOOST_TEST(loaded_tree != nullptr);
    if (loaded_tree) {
        BOOST_TEST(loaded_tree->countElements() == 3);
    }
    
    HashTable* loaded_table = databaseFindHashTable(&new_db, "test_hash");
    BOOST_TEST(loaded_table != nullptr);
    if (loaded_table) {
        BOOST_TEST(loaded_table->getSize() == 2);
    }
    
    databaseCleanup(&new_db);
}

// Тест сериализации отдельных структур
BOOST_AUTO_TEST_CASE(IndividualStructureSerializationTest) {
    Array* arr = databaseFindArray(&db, "test_array");
    BOOST_TEST(arr != nullptr);
    
    // Тестируем сериализацию массива
    std::stringstream text_stream;
    BOOST_TEST(Serializer::serializeArray(arr, text_stream, SerializationFormat::TEXT) == true);
    
    std::stringstream binary_stream;
    BOOST_TEST(Serializer::serializeArray(arr, binary_stream, SerializationFormat::BINARY) == true);
    
    // Проверяем что потоки не пустые
    BOOST_TEST(text_stream.str().length() > 0);
    BOOST_TEST(binary_stream.str().length() > 0);
}

// Тест десериализации отдельных структур
BOOST_AUTO_TEST_CASE(IndividualStructureDeserializationTest) {
    Array* original_arr = databaseFindArray(&db, "test_array");
    BOOST_TEST(original_arr != nullptr);
    
    // Сериализуем в текстовом формате
    std::stringstream text_stream;
    BOOST_TEST(Serializer::serializeArray(original_arr, text_stream, SerializationFormat::TEXT) == true);
    
    // Десериализуем в новый массив
    Array new_arr("new_array");
    BOOST_TEST(Serializer::deserializeArray(&new_arr, text_stream, SerializationFormat::TEXT) == true);
    
    // Проверяем что данные совпадают
    BOOST_TEST(new_arr.length() == original_arr->length());
    if (new_arr.length() == original_arr->length()) {
        BOOST_TEST(new_arr.get(0) == original_arr->get(0));
        BOOST_TEST(new_arr.get(1) == original_arr->get(1));
    }
}

// Тест обработки ошибок
BOOST_AUTO_TEST_CASE(ErrorHandlingTest) {
    // Попытка сериализации в невалидный путь
    BOOST_TEST(Serializer::serializeDatabase(&db, "/invalid/path/db.txt", SerializationFormat::TEXT) == false);
    
    // Попытка десериализации из несуществующего файла
    Database new_db;
    databaseInit(&new_db);
    BOOST_TEST(Serializer::deserializeDatabase(&new_db, "nonexistent.db", SerializationFormat::TEXT) == false);
    databaseCleanup(&new_db);
    
    // Сериализация nullptr
    BOOST_TEST(Serializer::serializeArray(nullptr, std::cout, SerializationFormat::TEXT) == false);
}

// Тест размера файлов разных форматов
BOOST_AUTO_TEST_CASE(FileSizeComparisonTest) {
    BOOST_TEST(Serializer::serializeDatabase(&db, text_filename, SerializationFormat::TEXT) == true);
    BOOST_TEST(Serializer::serializeDatabase(&db, binary_filename, SerializationFormat::BINARY) == true);
    
    size_t text_size = std::filesystem::file_size(text_filename);
    size_t binary_size = std::filesystem::file_size(binary_filename);
    
    // Оба файла должны быть непустыми
    BOOST_TEST(text_size > 0);
    BOOST_TEST(binary_size > 0);
    
    // Для небольших данных бинарный формат может быть больше из-за хранения длин строк
    // Поэтому просто выводим информацию для отладки
    BOOST_TEST_MESSAGE("Text file size: " << text_size << " bytes");
    BOOST_TEST_MESSAGE("Binary file size: " << binary_size << " bytes");
    
    // Проверяем, что оба формата успешно создали файлы
    BOOST_TEST(std::filesystem::exists(text_filename));
    BOOST_TEST(std::filesystem::exists(binary_filename));
}

// Тест целостности данных после сериализации/десериализации
BOOST_AUTO_TEST_CASE(DataIntegrityTest) {
    // Сериализуем в оба формата
    BOOST_TEST(Serializer::serializeDatabase(&db, text_filename, SerializationFormat::TEXT) == true);
    BOOST_TEST(Serializer::serializeDatabase(&db, binary_filename, SerializationFormat::BINARY) == true);
    
    // Десериализуем из текстового формата
    Database text_db;
    databaseInit(&text_db);
    BOOST_TEST(Serializer::deserializeDatabase(&text_db, text_filename, SerializationFormat::TEXT) == true);
    
    // Десериализуем из бинарного формата
    Database binary_db;
    databaseInit(&binary_db);
    BOOST_TEST(Serializer::deserializeDatabase(&binary_db, binary_filename, SerializationFormat::BINARY) == true);
    
    // Проверяем целостность данных для текстового формата
    Array* text_arr = databaseFindArray(&text_db, "test_array");
    BOOST_TEST(text_arr != nullptr);
    if (text_arr) {
        BOOST_TEST(text_arr->length() == 2);
        BOOST_TEST(text_arr->get(0) == "value1");
        BOOST_TEST(text_arr->get(1) == "value2");
    }
    
    // Проверяем целостность данных для бинарного формата
    Array* binary_arr = databaseFindArray(&binary_db, "test_array");
    BOOST_TEST(binary_arr != nullptr);
    if (binary_arr) {
        BOOST_TEST(binary_arr->length() == 2);
        BOOST_TEST(binary_arr->get(0) == "value1");
        BOOST_TEST(binary_arr->get(1) == "value2");
    }
    
    databaseCleanup(&text_db);
    databaseCleanup(&binary_db);
}

BOOST_AUTO_TEST_SUITE_END()
