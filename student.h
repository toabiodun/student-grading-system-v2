#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>
#include <stdexcept>

class Student {
private:
    std::string firstName;
    std::string lastName;
    std::vector<int> homeworkGrades;
    int examGrade;
    double finalGrade;
    
public:
    // Constructors
    Student();
    Student(const std::string& first, const std::string& last, 
            const std::vector<int>& homework, int exam);
    
    // Getters
    std::string getFirstName() const;
    std::string getLastName() const;
    std::vector<int> getHomeworkGrades() const;
    int getExamGrade() const;
    double getFinalGrade() const;
    
    // Setters with validation
    void setFirstName(const std::string& name);
    void setLastName(const std::string& name);
    void setHomeworkGrades(const std::vector<int>& grades);
    void setExamGrade(int grade);
    
    // Calculation
    void calculateFinalGrade(bool useAverage = true);
    
    // Validation
    static bool isValidName(const std::string& name);
    static bool isValidGrade(int grade);
};

#endif