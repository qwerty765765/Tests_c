#include <boost/test/unit_test.hpp>
#include "../Database.h"

struct DatabaseFixture {
    Database db;
    
    DatabaseFixture() {
        databaseInit(&db);
    }
    
    ~DatabaseFixture() {
        databaseCleanup(&db);
    }
};

BOOST_FIXTURE_TEST_SUITE(DatabaseTests, DatabaseFixture)

// ... остальные тесты остаются без изменений ...

// ИСПРАВЛЕННЫЙ тест очистки базы данных
BOOST_AUTO_TEST_CASE(DatabaseCleanupTest) {
    // Заполняем базу
    Array* arr = new Array("test_array");
    SinglyLinkedList* sll = new SinglyLinkedList("test_sll");
    Stack* stack = new Stack("test_stack");
    
    databaseAddArray(&db, arr);
    databaseAddSLL(&db, sll);
    databaseAddStack(&db, stack);
    
    // Проверяем что добавлено
    BOOST_TEST(db.arraysSize == 1);
    BOOST_TEST(db.sllSize == 1);
    BOOST_TEST(db.stacksSize == 1);
    
    // Очищаем - НЕ используем databaseCleanup здесь, так как фикстура сама вызовет его
    
    // Вместо этого проверяем что структуры созданы корректно
    BOOST_TEST(databaseFindArray(&db, "test_array") != nullptr);
    BOOST_TEST(databaseFindSLL(&db, "test_sll") != nullptr);
    BOOST_TEST(databaseFindStack(&db, "test_stack") != nullptr);
    
    // Фикстура автоматически вызовет databaseCleanup в деструкторе
}

// ДОБАВИТЬ этот тест для проверки очистки
BOOST_AUTO_TEST_CASE(DatabaseCleanupVerificationTest) {
    // Создаем временную базу для тестирования очистки
    Database temp_db;
    databaseInit(&temp_db);
    
    // Заполняем базу
    Array* arr = new Array("temp_array");
    SinglyLinkedList* sll = new SinglyLinkedList("temp_sll");
    
    databaseAddArray(&temp_db, arr);
    databaseAddSLL(&temp_db, sll);
    
    // Проверяем что добавлено
    BOOST_TEST(temp_db.arraysSize == 1);
    BOOST_TEST(temp_db.sllSize == 1);
    
    // Очищаем
    databaseCleanup(&temp_db);
    
    // Проверяем что все очищено
    BOOST_TEST(temp_db.arraysSize == 0);
    BOOST_TEST(temp_db.sllSize == 0);
    BOOST_TEST(temp_db.dllSize == 0);
    BOOST_TEST(temp_db.stacksSize == 0);
    BOOST_TEST(temp_db.queuesSize == 0);
    BOOST_TEST(temp_db.treesSize == 0);
    BOOST_TEST(temp_db.hashTablesSize == 0);
}

BOOST_AUTO_TEST_SUITE_END()
