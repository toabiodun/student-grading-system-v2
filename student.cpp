#include "student.h"
#include <algorithm>
#include <numeric>
#include <cmath>

// Constructor implementations
Student::Student() : firstName(""), lastName(""), examGrade(0), finalGrade(0.0) {}

Student::Student(const std::string& first, const std::string& last, 
                 const std::vector<int>& homework, int exam)
    : firstName(first), lastName(last), homeworkGrades(homework), examGrade(exam), finalGrade(0.0) {
    calculateFinalGrade();
}

// Getter implementations
std::string Student::getFirstName() const { return firstName; }
std::string Student::getLastName() const { return lastName; }
std::vector<int> Student::getHomeworkGrades() const { return homeworkGrades; }
int Student::getExamGrade() const { return examGrade; }
double Student::getFinalGrade() const { return finalGrade; }

// Setter implementations with exception handling
void Student::setFirstName(const std::string& name) {
    if (!isValidName(name)) {
        throw std::invalid_argument("Invalid first name: " + name);
    }
    firstName = name;
}

void Student::setLastName(const std::string& name) {
    if (!isValidName(name)) {
        throw std::invalid_argument("Invalid last name: " + name);
    }
    lastName = name;
}

void Student::setHomeworkGrades(const std::vector<int>& grades) {
    for (int grade : grades) {
        if (!isValidGrade(grade)) {
            throw std::invalid_argument("Invalid homework grade: " + std::to_string(grade));
        }
    }
    homeworkGrades = grades;
    calculateFinalGrade();
}

void Student::setExamGrade(int grade) {
    if (!isValidGrade(grade)) {
        throw std::invalid_argument("Invalid exam grade: " + std::to_string(grade));
    }
    examGrade = grade;
    calculateFinalGrade();
}

void Student::calculateFinalGrade(bool useAverage) {
    if (homeworkGrades.empty()) {
        finalGrade = examGrade * 0.6;
        return;
    }
    
    double homeworkScore;
    if (useAverage) {
        double sum = std::accumulate(homeworkGrades.begin(), homeworkGrades.end(), 0.0);
        homeworkScore = sum / homeworkGrades.size();
    }
    
    finalGrade = homeworkScore * 0.4 + examGrade * 0.6;
    finalGrade = std::round(finalGrade * 100) / 100; // Round to 2 decimal places
}

bool Student::isValidName(const std::string& name) {
    return !name.empty() && name.length() <= 50;
}

bool Student::isValidGrade(int grade) {
    return grade >= 0 && grade <= 10;
}