ACADEMIC MANAGEMENT SYSTEM (C++)

PROJECT DESCRIPTION
-------------------
This project is a console-based Academic Management System developed using C++.
It is designed to manage students across multiple classes where each class
shares a common set of subjects. The system calculates CGPA, displays class-wise
student lists, and generates rankings based on performance.

The application emphasizes clean design, strong input validation, and efficient
use of STL data structures.

FEATURES
--------
1. Supports multiple classes (e.g., CSE-A, ECE-B, etc.)
2. Each class defines subjects only once
3. Subject names are unique within a class
4. Students in the same class share the same subjects
5. CGPA calculation using subject credits
6. Class-wise student display
7. Class-wise ranking based on CGPA
8. Robust input validation (numeric and range checking)
9. Efficient storage using STL containers

TECHNOLOGIES USED
-----------------
Language: C++
Concepts:
- Structures and Classes
- STL Containers (map, vector, set)
- Sorting with custom comparators
- Input stream validation
- Modular programming

DATA STRUCTURES
---------------
- map<string, ClassRoom> : Stores multiple classes
- map<int, Student>     : Stores students within a class
- vector                : Stores subjects and marks
- set                   : Ensures unique subject names

HOW TO COMPILE
--------------
Using g++ compiler:

g++ academic_management.cpp -o academic_management

HOW TO RUN
----------
./academic_management

MENU OPTIONS
------------
1. Add Student
   - Creates a class if it does not exist
   - Defines subjects once per class
   - Accepts validated marks for each subject

2. Display Class Students
   - Shows all students in a class with CGPA

3. Class Ranking
   - Displays students ranked by CGPA in descending order

4. Exit
   - Terminates the program

VALIDATION RULES
----------------
- Subject names must be unique within a class
- Credits must be positive integers
- Marks must be numeric values between 0 and 100
- Duplicate roll numbers are not allowed within the same class

DESIGN HIGHLIGHTS
-----------------
- Separation of class-level and student-level data
- Defensive programming using stream state checks
- Scalable architecture allowing future enhancements
- Clean and minimal console interaction

POSSIBLE EXTENSIONS
-------------------
- File persistence for permanent storage
- Semester-wise subject management
- Subject-wise toppers
- Department-level analytics
- Graphical user interface


