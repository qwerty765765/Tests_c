#ifndef FILE_IO_H
#define FILE_IO_H

#include "Database.h"
#include <string>

bool saveDatabaseToFile(const Database* db, const std::string& filename);
bool loadDatabaseFromFile(Database* db, const std::string& filename);

#endif
