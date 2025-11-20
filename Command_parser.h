#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include "Database.h"
#include <string>

void processCommand(Database* db, const std::string& command);

#endif
