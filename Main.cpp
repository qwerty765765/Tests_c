#include <iostream>
#include <string>
#include "Database.h"
#include "Command_parser.h"
#include "File_io.h"
#include <cstring>

void printUsage() {
    std::cout << "Использование:" << std::endl;
    std::cout << " ./dbms --file <filename> --query <command>" << std::endl;
    std::cout << " ./dbms (для интерактивного режима)" << std::endl;
}

int main(int argc, char* argv[]) {
    Database db;
    databaseInit(&db);

    // Обработка аргументов командной строки
    if (argc > 1) {
        std::string filename;
        std::string query;
        
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "--file") == 0 && i + 1 < argc) {
                filename = argv[++i];
            } else if (strcmp(argv[i], "--query") == 0 && i + 1 < argc) {
                query = argv[++i];
            } else if (strcmp(argv[i], "--help") == 0) {
                printUsage();
                return 0;
            }
        }
        
        if (!filename.empty() && !query.empty()) {
            // Загружаем базу данных из файла
            if (!loadDatabaseFromFile(&db, filename)) {
                std::cout << "Создан новый файл: " << filename << std::endl;
            }
            
            // Выполняем команду
            processCommand(&db, query);
            
            // Сохраняем изменения
            if (saveDatabaseToFile(&db, filename)) {
                std::cout << "Изменения сохранены в файл: " << filename << std::endl;
            } else {
                std::cout << "Ошибка сохранения файла: " << filename << std::endl;
            }
            
            databaseCleanup(&db);
            return 0;
        } else {
            printUsage();
            return 1;
        }
    }

    // Интерактивный режим (старый функционал)
    std::cout << "=== Система управления базами данных ===" << std::endl;
    std::cout << "Введите HELP для списка команд" << std::endl;
    
    std::string command;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, command);
        
        if (command == "EXIT") {
            break;
        }
        
        processCommand(&db, command);
    }
    
    databaseCleanup(&db);
    std::cout << "До свидания!" << std::endl;
    return 0;
}
