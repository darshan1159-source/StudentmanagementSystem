#ifndef STUDENT_DSA_H
#define STUDENT_DSA_H

#include "Student.h"
#include <vector>
#include <string>

class StudentDSA {
private:
    std::vector<Student> a;
    std::string filename;

    void load();
    void save() const;

    void sortByRoll();
    int binarySearchRoll(int roll); // manual binary search

public:
    explicit StudentDSA(const std::string& fileName = "students.txt");

    bool addStudent(int roll, const std::string& name, int marks); // false if roll exists
    bool deleteStudent(int roll);                                  // false if not found
    const Student* searchStudent(int roll);                        // nullptr if not found

    void displayAllSortedByRoll() const;

    void sortByMarksDesc();
    void sortByNameAsc();

    int count() const;
};

#endif
