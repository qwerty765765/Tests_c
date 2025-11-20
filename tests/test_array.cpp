#include <boost/test/unit_test.hpp>
#include "../Array.h"

BOOST_AUTO_TEST_SUITE(ArrayTests)

BOOST_AUTO_TEST_CASE(ConstructorTest) {
    Array arr("test_array");
    BOOST_TEST(arr.getName() == "test_array");
    BOOST_TEST(arr.isEmpty() == true);
    BOOST_TEST(arr.length() == 0);
}

BOOST_AUTO_TEST_CASE(PushBackTest) {
    Array arr("test_array");
    
    arr.pushBack("value1");
    BOOST_TEST(arr.length() == 1);
    BOOST_TEST(arr.get(0) == "value1");
    
    arr.pushBack("value2");
    BOOST_TEST(arr.length() == 2);
    BOOST_TEST(arr.get(1) == "value2");
}

BOOST_AUTO_TEST_CASE(InsertTest) {
    Array arr("test_array");
    arr.pushBack("value1");
    arr.pushBack("value3");
    
    arr.insert(1, "value2");
    BOOST_TEST(arr.length() == 3);
    BOOST_TEST(arr.get(1) == "value2");
    BOOST_TEST(arr.get(2) == "value3");
}

BOOST_AUTO_TEST_CASE(RemoveTest) {
    Array arr("test_array");
    arr.pushBack("value1");
    arr.pushBack("value2");
    arr.pushBack("value3");
    
    arr.remove(1);
    BOOST_TEST(arr.length() == 2);
    BOOST_TEST(arr.get(0) == "value1");
    BOOST_TEST(arr.get(1) == "value3");
}

BOOST_AUTO_TEST_CASE(ReplaceTest) {
    Array arr("test_array");
    arr.pushBack("old_value");
    
    arr.replace(0, "new_value");
    BOOST_TEST(arr.get(0) == "new_value");
}

BOOST_AUTO_TEST_CASE(OutOfBoundsTest) {
    Array arr("test_array");
    
    BOOST_CHECK_THROW(arr.get(0), std::out_of_range);
    BOOST_CHECK_THROW(arr.insert(1, "value"), std::out_of_range);
    BOOST_CHECK_THROW(arr.remove(0), std::out_of_range);
    BOOST_CHECK_THROW(arr.replace(0, "value"), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(ResizeTest) {
    Array arr("test_array");
    
    for(int i = 0; i < 15; i++) {
        arr.pushBack("value" + std::to_string(i));
    }
    
    BOOST_TEST(arr.length() == 15);
    BOOST_TEST(arr.get(14) == "value14");
}

BOOST_AUTO_TEST_CASE(EmptyArrayOperationsTest) {
    Array arr("empty_array");
    
    BOOST_TEST(arr.length() == 0);
    BOOST_TEST(arr.isEmpty() == true);
    BOOST_CHECK_THROW(arr.get(0), std::out_of_range);
    BOOST_CHECK_THROW(arr.remove(0), std::out_of_range);
    BOOST_CHECK_THROW(arr.replace(0, "value"), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(ArrayMassiveOperationsTest) {
    Array arr("massive_array");
    
    for(int i = 0; i < 1000; i++) {
        arr.pushBack("value" + std::to_string(i));
    }
    
    BOOST_TEST(arr.length() == 1000);
    BOOST_TEST(arr.get(999) == "value999");
    
    for(int i = 0; i < 1000; i++) {
        arr.remove(0);
    }
    
    BOOST_TEST(arr.isEmpty() == true);
}

BOOST_AUTO_TEST_CASE(ArrayGetDataTest) {
    Array arr("data_test");
    arr.pushBack("value1");
    arr.pushBack("value2");
    
    const std::string* data = arr.getData();
    BOOST_TEST(data != nullptr);
    BOOST_TEST(data[0] == "value1");
    BOOST_TEST(data[1] == "value2");
}

BOOST_AUTO_TEST_CASE(ArrayInsertAtBoundariesTest) {
    Array arr("boundary_array");
    
    arr.insert(0, "first");
    BOOST_TEST(arr.get(0) == "first");
    
    arr.insert(1, "last");
    BOOST_TEST(arr.get(1) == "last");
    
    arr.insert(1, "middle");
    BOOST_TEST(arr.get(1) == "middle");
    BOOST_TEST(arr.length() == 3);
}

BOOST_AUTO_TEST_CASE(ArrayCleanupTest) {
    Array arr("cleanup_test");
    arr.pushBack("value1");
    arr.pushBack("value2");
    
    BOOST_TEST(arr.isEmpty() == false);
    BOOST_TEST(arr.length() == 2);
    
    arr.cleanup();
    
    BOOST_TEST(arr.isEmpty() == true);
    BOOST_TEST(arr.length() == 0);
    
    // После cleanup массив должен быть пустым, но работоспособным
    BOOST_CHECK_THROW(arr.get(0), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(ArrayReuseAfterCleanupTest) {
    Array arr("reuse_test");
    
    // Первое использование
    arr.pushBack("value1");
    arr.pushBack("value2");
    BOOST_TEST(arr.length() == 2);
    BOOST_TEST(arr.get(0) == "value1");
    
    // Очистка
    arr.cleanup();
    BOOST_TEST(arr.isEmpty() == true);
    BOOST_TEST(arr.length() == 0);
    
    // Повторное использование после cleanup
    arr.pushBack("new_value1");
    arr.pushBack("new_value2");
    BOOST_TEST(arr.length() == 2);
    BOOST_TEST(arr.get(0) == "new_value1");
    BOOST_TEST(arr.get(1) == "new_value2");
}

BOOST_AUTO_TEST_CASE(ArrayCleanupEmptyTest) {
    Array arr("cleanup_empty_test");
    
    // Cleanup пустого массива
    arr.cleanup();
    BOOST_TEST(arr.isEmpty() == true);
    BOOST_TEST(arr.length() == 0);
    
    // Можно использовать после cleanup пустого массива
    arr.pushBack("value");
    BOOST_TEST(arr.length() == 1);
    BOOST_TEST(arr.get(0) == "value");
}

BOOST_AUTO_TEST_SUITE_END()
