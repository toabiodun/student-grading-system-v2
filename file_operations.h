#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "student.h"
#include <vector>
#include <string>
#include <stdexcept>

class FileOperations {
public:
    static std::vector<Student> readStudentsFromFile(const std::string& filename);
    static void writeStudentsToFile(const std::vector<Student>& students, const std::string& filename);
    static void generateStudentFiles();
    
private:
    static Student parseStudentLine(const std::string& line);
    static std::string studentToString(const Student& student);
};

#endif