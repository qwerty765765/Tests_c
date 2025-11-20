#include <boost/test/unit_test.hpp>
#include "../Hash_table.h"

BOOST_AUTO_TEST_SUITE(HashTableTests)

// Тест конструктора и начального состояния хеш-таблицы
BOOST_AUTO_TEST_CASE(ConstructorTest) {
    HashTable table("test_hash");
    BOOST_TEST(table.getName() == "test_hash");
    BOOST_TEST(table.isEmpty() == true);  // Новая таблица должна быть пустой
    BOOST_TEST(table.getSize() == 0);     // Размер должен быть 0
}

// Тест вставки и поиска элементов в хеш-таблице
BOOST_AUTO_TEST_CASE(InsertSearchTest) {
    HashTable table("test_hash");
    
    // Вставляем пары ключ-значение
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    
    BOOST_TEST(table.isEmpty() == false);  // Таблица не должна быть пустой
    BOOST_TEST(table.getSize() == 2);      // Размер должен быть 2
    
    std::string value;
    BOOST_TEST(table.search("key1", value) == true);  // Поиск первого ключа
    BOOST_TEST(value == "value1");                    // Значение должно совпадать
    BOOST_TEST(table.search("key2", value) == true);  // Поиск второго ключа
    BOOST_TEST(value == "value2");                    // Значение должно совпадать
}

// Тест обновления значения существующего ключа
BOOST_AUTO_TEST_CASE(UpdateValueTest) {
    HashTable table("test_hash");
    
    table.insert("key1", "value1");
    table.insert("key1", "new_value"); // Обновление значения
    
    std::string value;
    BOOST_TEST(table.search("key1", value) == true);  // Ключ должен находиться
    BOOST_TEST(value == "new_value");                 // Значение должно обновиться
    BOOST_TEST(table.getSize() == 1);                 // Размер не должен измениться (не дубликат)
}

// Тест удаления элементов из хеш-таблицы
BOOST_AUTO_TEST_CASE(RemoveTest) {
    HashTable table("test_hash");
    
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    
    BOOST_TEST(table.remove("key1") == true);  // Удаление существующего ключа
    BOOST_TEST(table.getSize() == 1);          // Размер должен уменьшиться
    
    std::string value;
    BOOST_TEST(table.search("key1", value) == false); // Удаленный ключ не должен находиться
    BOOST_TEST(table.search("key2", value) == true);  // Оставшийся ключ должен находиться
    
    BOOST_TEST(table.remove("non_existent") == false); // Удаление несуществующего ключа
}

// Тест автоматического увеличения размера хеш-таблицы
BOOST_AUTO_TEST_CASE(ResizeTest) {
    HashTable table("test_hash");
    
    // Вставляем больше элементов чем начальная емкость (вызовет ресайз)
    for(int i = 0; i < 20; i++) {
        table.insert("key" + std::to_string(i), "value" + std::to_string(i));
    }
    
    BOOST_TEST(table.getSize() == 20);  // Все элементы должны быть добавлены
    
    // Проверяем что все элементы доступны после ресайза
    std::string value;
    for(int i = 0; i < 20; i++) {
        BOOST_TEST(table.search("key" + std::to_string(i), value) == true);
        BOOST_TEST(value == "value" + std::to_string(i));
    }
}

// Тест методов доступа к элементам хеш-записи
BOOST_AUTO_TEST_CASE(HashEntryGettersTest) {
    HashEntry entry1("key1", "value1");
    HashEntry entry2("key2", "value2", &entry1); // entry2 указывает на entry1
    
    BOOST_TEST(entry1.getKey() == "key1");      // Ключ первой записи
    BOOST_TEST(entry1.getValue() == "value1");  // Значение первой записи
    BOOST_TEST(entry1.getNext() == nullptr);    // У первой записи нет следующей
    
    BOOST_TEST(entry2.getKey() == "key2");      // Ключ второй записи
    BOOST_TEST(entry2.getValue() == "value2");  // Значение второй записи
    BOOST_TEST(entry2.getNext() == &entry1);    // Вторая запись указывает на первую
}

// Тест обработки коллизий хешей
BOOST_AUTO_TEST_CASE(CollisionTest) {
    HashTable table("collision_test");
    
    // Вставляем элементы которые могут создать коллизии (одинаковый хеш)
    table.insert("abc", "value1");
    table.insert("cba", "value2"); // Возможная коллизия
    
    std::string value;
    BOOST_TEST(table.search("abc", value) == true);  // Оба ключа должны находиться
    BOOST_TEST(value == "value1");
    BOOST_TEST(table.search("cba", value) == true);
    BOOST_TEST(value == "value2");
}

// Тест операций с пустой хеш-таблицей
BOOST_AUTO_TEST_CASE(EmptyTableOperationsTest) {
    HashTable table("empty_table");
    
    BOOST_TEST(table.isEmpty() == true);  // Таблица должна быть пустой
    BOOST_TEST(table.getSize() == 0);     // Размер должен быть 0
    
    std::string value;
    BOOST_TEST(table.search("nonexistent", value) == false); // Поиск в пустой таблице
    BOOST_TEST(table.remove("nonexistent") == false);        // Удаление из пустой таблицы
}

// Тест метода вывода хеш-таблицы (проверка что не падает)
BOOST_AUTO_TEST_CASE(HashTablePrintTest) {
    HashTable table("print_test");
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    
    // Проверяем что метод печати не вызывает ошибок
    BOOST_CHECK_NO_THROW(table.print());
}

// Тест очистки хеш-таблицы
BOOST_AUTO_TEST_CASE(HashTableCleanupTest) {
    HashTable table("cleanup_test");
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    table.insert("key3", "value3");
    
    BOOST_TEST(table.isEmpty() == false);  // Проверяем что таблица не пустая
    
    table.cleanup();  // Очищаем таблицу
    
    BOOST_TEST(table.isEmpty() == true);  // Таблица должна быть пустой
    BOOST_TEST(table.getSize() == 0);     // Размер должен быть 0
    
    // После очистки можно снова использовать таблицу
    table.insert("new_key", "new_value");
    BOOST_TEST(table.getSize() == 1);     // Размер должен быть 1
    
    std::string value;
    BOOST_TEST(table.search("new_key", value) == true);  // Новый ключ должен находиться
    BOOST_TEST(value == "new_value");                    // Значение должно совпадать
}

// Тест изменения емкости хеш-таблицы
BOOST_AUTO_TEST_CASE(HashTableCapacityTest) {
    HashTable table("capacity_test");
    
    BOOST_TEST(table.getCapacity() == 10);  // Начальная емкость должна быть 10
    
    // Добавляем элементы чтобы вызвать ресайз (при 70% заполнения)
    for(int i = 0; i < 10; i++) {
        table.insert("key" + std::to_string(i), "value" + std::to_string(i));
    }
    
    // После 7 элементов (70%) должен произойти ресайз
    BOOST_TEST(table.getCapacity() > 10);  // Емкость должна увеличиться
}

// Тест работы с большим количеством элементов
BOOST_AUTO_TEST_CASE(MassiveOperationsTest) {
    HashTable table("massive_test");
    
    // Добавляем 100 элементов для тестирования производительности
    for(int i = 0; i < 100; i++) {
        table.insert("key" + std::to_string(i), "value" + std::to_string(i));
    }
    
    BOOST_TEST(table.getSize() == 100);  // Все элементы должны быть добавлены
    
    // Проверяем поиск всех элементов
    std::string value;
    for(int i = 0; i < 100; i++) {
        BOOST_TEST(table.search("key" + std::to_string(i), value) == true);
        BOOST_TEST(value == "value" + std::to_string(i));
    }
    
    // Удаляем половину элементов
    for(int i = 0; i < 50; i++) {
        BOOST_TEST(table.remove("key" + std::to_string(i)) == true);
    }
    
    BOOST_TEST(table.getSize() == 50);  // Должно остаться 50 элементов
    
    // Проверяем что оставшиеся элементы на месте
    for(int i = 50; i < 100; i++) {
        BOOST_TEST(table.search("key" + std::to_string(i), value) == true);
    }
}

// Тест доступа к внутренним бакетам хеш-таблицы
BOOST_AUTO_TEST_CASE(HashTableGetBucketsTest) {
    HashTable table("buckets_test");
    table.insert("key1", "value1");
    
    const std::vector<HashEntry*>& buckets = table.getBuckets();
    BOOST_TEST(buckets.size() == table.getCapacity());  // Количество бакетов должно совпадать с емкостью
    
    // Проверяем что хотя бы один бакет не пустой (есть данные)
    bool hasEntry = false;
    for(size_t i = 0; i < buckets.size(); i++) {
        if(buckets[i] != nullptr) {
            hasEntry = true;
            break;
        }
    }
    BOOST_TEST(hasEntry == true);  // Должен быть хотя бы один непустой бакет
}

BOOST_AUTO_TEST_SUITE_END()
