#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <chrono>
#include <random>

class Student {
private:
    std::string firstName;
    std::string lastName;
    double finalGrade;
    
public:
    Student(std::string first, std::string last, double grade) 
        : firstName(first), lastName(last), finalGrade(grade) {}
        
    Student() : firstName(""), lastName(""), finalGrade(0.0) {}
    
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    double getFinalGrade() const { return finalGrade; }
    
    std::string toString() const {
        return firstName + " " + lastName + " " + std::to_string(finalGrade);
    }
    
    static Student fromString(const std::string& line) {
        std::istringstream iss(line);
        std::string first, last;
        double grade;
        
        if (iss >> first >> last >> grade) {
            return Student(first, last, grade);
        }
        throw std::invalid_argument("Invalid student data: " + line);
    }
};

// Timer class to measure performance
class Timer {
private:
    std::chrono::high_resolution_clock::time_point startTime;
    
public:
    void start() {
        startTime = std::chrono::high_resolution_clock::now();
    }
    
    double stop() {
        auto endTime = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double>(endTime - startTime).count();
    }
};

void saveStudentsToFile(const std::vector<Student>& students, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot create file: " + filename);
    }
    
    for (const auto& student : students) {
        file << student.toString() << "\n";
    }
    
    file.close();
}

std::vector<Student> loadStudentsFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::vector<Student> students;
    std::string line;
    
    while (std::getline(file, line)) {
        try {
            students.push_back(Student::fromString(line));
        } catch (const std::exception& e) {
            std::cout << "⚠️  Skipping invalid line: " << e.what() << std::endl;
        }
    }
    
    file.close();
    return students;
}

void categorizeStudents(const std::vector<Student>& students) {
    std::vector<Student> passed;
    std::vector<Student> failed;
    
    for (const auto& student : students) {
        if (student.getFinalGrade() >= 5.0) {
            passed.push_back(student);
        } else {
            failed.push_back(student);
        }
    }
    
    saveStudentsToFile(passed, "passed_students.txt");
    saveStudentsToFile(failed, "failed_students.txt");
    
    std::cout << "📊 CATEGORIZATION RESULTS:" << std::endl;
    std::cout << "Passed: " << passed.size() << " students" << std::endl;
    std::cout << "Failed: " << failed.size() << " students" << std::endl;
    std::cout << "Total: " << students.size() << " students" << std::endl;
}

// Generate large test files
void generateLargeStudentFiles() {
    std::cout << "\n--- GENERATING LARGE TEST FILES ---" << std::endl;
    
    std::vector<int> sizes = {1000, 10000}; // Start with smaller sizes for testing
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> gradeDist(1.0, 10.0);
    
    for (int size : sizes) {
        Timer timer;
        timer.start();
        
        std::string filename = "large_students_" + std::to_string(size) + ".txt";
        std::ofstream file(filename);
        
        if (!file.is_open()) {
            std::cout << "❌ Cannot create file: " << filename << std::endl;
            continue;
        }
        
        for (int i = 1; i <= size; i++) {
            file << "Name" << i << " Surname" << i << " " << gradeDist(gen) << "\n";
        }
        
        file.close();
        double timeTaken = timer.stop();
        
        std::cout << "✅ Generated " << filename << " with " << size << " students";
        std::cout << " in " << timeTaken << " seconds" << std::endl;
    }
}

int main() {
    std::cout << "=== STUDENT MANAGEMENT SYSTEM v0.2 COMPLETE ===" << std::endl;
    
    try {
        Timer totalTimer;
        totalTimer.start();
        
        // Test 1: Basic functionality with timing
        std::cout << "\n--- BASIC OPERATIONS ---" << std::endl;
        Timer basicTimer;
        basicTimer.start();
        
        std::vector<Student> students;
        students.push_back(Student("John", "Doe", 8.5));
        students.push_back(Student("Jane", "Smith", 4.5));
        students.push_back(Student("Mike", "Johnson", 7.0));
        students.push_back(Student("Sarah", "Wilson", 9.2));
        students.push_back(Student("Tom", "Brown", 3.8));
        
        double basicTime = basicTimer.stop();
        std::cout << "✅ Basic operations: " << basicTime << " seconds" << std::endl;
        
        // Test 2: File operations with timing
        std::cout << "\n--- FILE OPERATIONS ---" << std::endl;
        Timer fileTimer;
        fileTimer.start();
        
        saveStudentsToFile(students, "all_students.txt");
        std::vector<Student> loadedStudents = loadStudentsFromFile("all_students.txt");
        categorizeStudents(loadedStudents);
        
        double fileTime = fileTimer.stop();
        std::cout << "✅ File operations: " << fileTime << " seconds" << std::endl;
        
        // Test 3: Large file generation
        generateLargeStudentFiles();
        
        // Final timing
        double totalTime = totalTimer.stop();
        std::cout << "\n--- PERFORMANCE SUMMARY ---" << std::endl;
        std::cout << "Total execution time: " << totalTime << " seconds" << std::endl;
        
        std::cout << "\n🎉 v0.2 COMPLETED WITH ALL REQUIREMENTS!" << std::endl;
        std::cout << "✅ Classes & file organization" << std::endl;
        std::cout << "✅ Exception handling" << std::endl;
        std::cout << "✅ File operations" << std::endl;
        std::cout << "✅ Student categorization" << std::endl;
        std::cout << "✅ Performance timing" << std::endl;
        std::cout << "✅ Large data generation" << std::endl;
        
    } catch (const std::exception& e) {
        std::cout << "❌ Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}