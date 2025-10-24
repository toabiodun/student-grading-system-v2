#include "file_operations.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <random>
#include <stdexcept>

std::vector<Student> FileOperations::readStudentsFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::vector<Student> students;
    std::string line;
    
    while (std::getline(file, line)) {
        try {
            Student student = parseStudentLine(line);
            students.push_back(student);
        } catch (const std::exception& e) {
            std::cerr << "Error parsing line: " << e.what() << std::endl;
        }
    }
    
    file.close();
    return students;
}

void FileOperations::writeStudentsToFile(const std::vector<Student>& students, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot create file: " + filename);
    }
    
    for (const auto& student : students) {
        file << studentToString(student) << "\n";
    }
    
    file.close();
}

Student FileOperations::parseStudentLine(const std::string& line) {
    std::istringstream iss(line);
    std::string firstName, lastName;
    std::vector<int> homeworkGrades;
    int examGrade;
    
    if (!(iss >> firstName >> lastName)) {
        throw std::invalid_argument("Invalid name format");
    }
    
    int grade;
    while (iss >> grade) {
        if (!Student::isValidGrade(grade)) {
            throw std::invalid_argument("Invalid grade value: " + std::to_string(grade));
        }
        homeworkGrades.push_back(grade);
    }
    
    if (homeworkGrades.empty()) {
        throw std::invalid_argument("No grades provided");
    }
    
    // Last grade is exam grade
    examGrade = homeworkGrades.back();
    homeworkGrades.pop_back();
    
    return Student(firstName, lastName, homeworkGrades, examGrade);
}

std::string FileOperations::studentToString(const Student& student) {
    std::ostringstream oss;
    oss << student.getFirstName() << " " << student.getLastName();
    
    const auto& homeworkGrades = student.getHomeworkGrades();
    for (int grade : homeworkGrades) {
        oss << " " << grade;
    }
    
    oss << " " << student.getExamGrade();
    return oss.str();
}

void FileOperations::generateStudentFiles() {
    std::vector<int> sizes = {1000, 10000, 100000, 1000000};
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> gradeDist(1, 10);
    std::uniform_int_distribution<> hwCountDist(3, 7);
    
    for (int size : sizes) {
        std::string filename = "students_" + std::to_string(size) + ".txt";
        std::ofstream file(filename);
        
        if (!file.is_open()) {
            std::cerr << "Cannot create file: " << filename << std::endl;
            continue;
        }
        
        std::cout << "Generating " << size << " records in " << filename << std::endl;
        
        for (int i = 1; i <= size; i++) {
            file << "Name" << i << " Surname" << i;
            
            int hwCount = hwCountDist(gen);
            for (int j = 0; j < hwCount; j++) {
                file << " " << gradeDist(gen);
            }
            
            file << " " << gradeDist(gen); // Exam grade
            file << "\n";
        }
        
        file.close();
        std::cout << "Finished generating " << filename << std::endl;
    }
}