STUDENT MANAGEMENT SYSTEM v0.2
By: Abiodun Tomiwa
Date: Friday 24th of October 2024

FEATURES IMPLEMENTED:
- Complete class organization with separate .h and .cpp files
- Exception handling for error management
- File operations (read/write students from files)
- Student categorization into passed/failed groups
- Performance timing measurements
- Large data file generation (1,000-10,000 records)

COMPILATION INSTRUCTIONS:
g++ -std=c++11 -o program main.cpp student.cpp file_operations.cpp

EXECUTION INSTRUCTIONS:
./program

FILES INCLUDED:
- student.h, student.cpp - Student class definition and implementation
- file_operations.h, file_operations.cpp - File handling functions
- main.cpp - Main program with testing and timing
- Generated test files showing program output

PROGRAM OUTPUT:
- Creates all_students.txt with all test data
- Creates passed_students.txt with students scoring >= 5.0
- Creates failed_students.txt with students scoring < 5.0
- Generates large test files with 1,000-10,000 records
- Displays performance timing for all operations