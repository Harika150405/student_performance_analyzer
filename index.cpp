#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;
void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
struct SubjectTemplate {
    string name;
    int credits;
};
struct Student {
    int rollNo;
    string name;
    vector<int> marks;

    double calculateCGPA(const vector<SubjectTemplate>& subjects) const {
        double totalPoints = 0, totalCredits = 0;

        for (size_t i = 0; i < subjects.size(); i++) {
            int m = marks[i];
            int gp;

            if (m >= 91) gp = 10;
            else if (m >= 81) gp = 9;
            else if (m >= 71) gp = 8;
            else if (m >= 61) gp = 7;
            else if (m >= 51) gp = 6;
            else if (m >= 41) gp = 5;
            else gp = 0;

            totalPoints += gp * subjects[i].credits;
            totalCredits += subjects[i].credits;
        }
        return totalCredits == 0 ? 0 : totalPoints / totalCredits;
    }
};
struct ClassRoom {
    vector<SubjectTemplate> subjects;
    map<int, Student> students;
};
map<string, ClassRoom> classes;
void addClassSubjects(ClassRoom& cls) {
    int n;
    cout << "Enter number of subjects: ";
    cin >> n;
    clearInput();
    set<string> uniqueSubjects;
    for (int i = 0; i < n; ) {
        SubjectTemplate sub;
        cout << "Subject name: ";
        getline(cin, sub.name);
        if (uniqueSubjects.count(sub.name)) {
            cout << "Duplicate subject name. Try again.\n";
            continue;
        }
        cout << "Credits: ";
        cin >> sub.credits;
        clearInput();
        if (sub.credits <= 0) {
            cout << "credits must be positive.\n";
            continue;
        }
        uniqueSubjects.insert(sub.name);
        cls.subjects.push_back(sub);
        i++;
    }
    cout << "Subjects added successfully.\n";
}
void addStudent() {
    string className;
    cout << "Enter class name: ";
    clearInput();
    getline(cin, className);
    ClassRoom& cls = classes[className];
    if (cls.subjects.empty()) {
        addClassSubjects(cls);
    }
    Student s;
    cout << "Roll No: ";
    cin >> s.rollNo;
    if (cls.students.count(s.rollNo)) {
        cout << "Roll number already exists\n";
        return;
    }
    cout << "Name: ";
    clearInput();
    getline(cin, s.name);
    cout << "\nEnter marks:\n";
    for (auto& sub : cls.subjects) {
        int m;
        while (true) {
            cout << sub.name << ": ";
            cin >> m;
            if (m < 0 || m > 100) {
                cout << "Invalid marks! Enter value between 0 and 100.\n";
            } else {
                break;
            }
        }
        s.marks.push_back(m);
    }
    cls.students[s.rollNo] = s;
    cout << "Student added successfully\n";
}
void displayClass() {
    string className;
    cout << "\nEnter class name: ";
    clearInput();
    getline(cin, className);
    if (!classes.count(className)) {
        cout << "Class not found\n";
        return;
    }
    ClassRoom& cls = classes[className];
    cout << "\n--- Students of " << className << " ---\n";
    for (auto& p : cls.students) {
        cout << p.second.rollNo << " - " << p.second.name
             << " | CGPA: "
             << fixed << setprecision(2)
             << p.second.calculateCGPA(cls.subjects) << "\n";
    }
}
void classRanking() {
    string className;
    cout << "\nEnter class name: ";
    clearInput();
    getline(cin, className);
    if (!classes.count(className)) {
        cout << "Class not found\n";
        return;
    }
    ClassRoom& cls = classes[className];
    vector<Student> list;
    for (auto& p : cls.students)
        list.push_back(p.second);
    sort(list.begin(), list.end(),
         [&](const Student& a, const Student& b) {
             return a.calculateCGPA(cls.subjects) >
                    b.calculateCGPA(cls.subjects);
         });
    cout << "\n--- Ranking (" << className << ") ---\n";
    int rank = 1;
    for (auto& s : list) {
        cout << rank++ << ". "
             << s.rollNo << " "
             << s.name << " | CGPA: "
             << fixed << setprecision(2)
             << s.calculateCGPA(cls.subjects) << "\n";
    }
}
int main() {
    int choice;
    do {
        cout << "\n========== Academic Management System ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display Class Students\n";
        cout << "3. Class Ranking\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayClass(); break;
            case 3: classRanking(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice\n";
        }
    } while (choice != 4);
    return 0;
}
