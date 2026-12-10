#pragma once
#include <string>
#include <vector>

#include "Library.h"
#include "Student.h"

namespace storage {
extern const char* const kResourceFile;
extern const char* const kUserFile;
extern const char* const kRecordFile;

bool saveResources(const std::vector<BookResource*>& items, const std::string& path);
bool loadResources(Library& library, const std::string& path);

bool saveUsers(const std::vector<Student>& users, const std::string& path);
bool loadUsers(std::vector<Student>& users, const std::string& path);

bool saveRecords(const std::vector<Student>& users, const std::string& path);
bool loadRecords(std::vector<Student>& users, const std::string& path);

std::vector<std::string> split(const std::string& text, char delimiter);
std::string trim(const std::string& text);
}  
