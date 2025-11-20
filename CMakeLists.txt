cmake_minimum_required(VERSION 3.10)
project(DBMS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройки для покрытия кода
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -g -O0")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fprofile-arcs -ftest-coverage")

# Поиск зависимостей
find_package(Boost REQUIRED COMPONENTS unit_test_framework)
find_package(benchmark REQUIRED)

# Основная программа
add_executable(dbms
    Main.cpp
    Array.cpp
    Singly_linked_list.cpp
    Doubly_linked_list.cpp
    Stack.cpp
    Queue.cpp
    Avl_tree.cpp
    Hash_table.cpp
    Database.cpp
    Serializer.cpp
    Command_parser.cpp
    File_io.cpp
)

target_include_directories(dbms PUBLIC .)

# Тесты
add_executable(tests
    tests/test_main.cpp
    tests/test_array.cpp
    tests/test_singly_linked_list.cpp
    tests/test_doubly_linked_list.cpp
    tests/test_stack.cpp
    tests/test_queue.cpp
    tests/test_avl_tree.cpp
    tests/test_hash_table.cpp
    tests/test_database.cpp
    tests/test_command_parser.cpp
    tests/test_serializer.cpp
    tests/test_file_io.cpp
    Array.cpp
    Singly_linked_list.cpp
    Doubly_linked_list.cpp
    Stack.cpp
    Queue.cpp
    Avl_tree.cpp
    Hash_table.cpp
    Database.cpp
    Serializer.cpp
    Command_parser.cpp
    File_io.cpp
)

target_include_directories(tests PUBLIC .)
target_link_libraries(tests ${Boost_LIBRARIES})

# Бенчмарки
add_executable(benchmarks
    benchmarks/benchmark_main.cpp
    benchmarks/benchmark_structures.cpp
    benchmarks/benchmark_operations.cpp
    Array.cpp
    Singly_linked_list.cpp
    Doubly_linked_list.cpp
    Stack.cpp
    Queue.cpp
    Avl_tree.cpp
    Hash_table.cpp
    Database.cpp
)

target_include_directories(benchmarks PUBLIC .)
target_link_libraries(benchmarks benchmark::benchmark)

# Цель для запуска тестов
add_custom_target(run_tests
    COMMAND ./tests
    DEPENDS tests
)

# Цель для покрытия кода
add_custom_target(coverage
    COMMAND find . -name "*.gcda" -delete;
    COMMAND ./tests
    COMMAND lcov --capture --directory . --output-file coverage.info
    COMMAND lcov --remove coverage.info '/usr/*' 'tests/*' 'benchmarks/*' --output-file coverage.info
    COMMAND genhtml coverage.info --output-directory coverage_report
    COMMAND echo "Coverage report generated in coverage_report/"
    DEPENDS tests
)

# Цель для запуска бенчмарков
add_custom_target(run_benchmarks
    COMMAND ./benchmarks
    DEPENDS benchmarks
)
find_program(CLANG_FORMAT_EXE NAMES clang-format)
if(CLANG_FORMAT_EXE)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXE} -i *.cpp *.h
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Автоматическое форматирование всего кода"
    )
    message(STATUS "Clang-Format найден: ${CLANG_FORMAT_EXE}")
else()
    message(WARNING "Clang-Format не найден! Установите: sudo apt install clang-format")
endif()

# CppCheck для статического анализа
find_program(CPPCHECK_EXE NAMES cppcheck)
if(CPPCHECK_EXE)
    add_custom_target(check
        COMMAND ${CPPCHECK_EXE} --enable=warning,performance,portability *.cpp *.h
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Статический анализ кода"
    )
    message(STATUS "CppCheck найден: ${CPPCHECK_EXE}")
else()
    message(WARNING "CppCheck не найден! Установите: sudo apt install cppcheck")
endif()

# Комбинированная цель
add_custom_target(lint
    COMMAND ${CMAKE_COMMAND} --build . --target format
    COMMAND ${CMAKE_COMMAND} --build . --target check
    COMMENT "Запуск всех линтеров"
)
