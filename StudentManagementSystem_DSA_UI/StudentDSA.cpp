#include "StudentDSA.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

StudentDSA::StudentDSA(const std::string& fileName) : filename(fileName) {
    load();
}

void StudentDSA::load() {
    a.clear();
    std::ifstream fin(filename);
    if (!fin.is_open()) return;

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string r, n, m;

        std::getline(ss, r, ',');
        std::getline(ss, n, ',');
        std::getline(ss, m);

        try {
            Student s;
            s.roll = std::stoi(r);
            s.name = n;
            s.marks = std::stoi(m);
            a.push_back(s);
        } catch (...) {
            // skip bad lines
        }
    }
}

void StudentDSA::save() const {
    std::ofstream fout(filename, std::ios::trunc);
    for (const auto& s : a) {
        fout << s.roll << "," << s.name << "," << s.marks << "\n";
    }
}

void StudentDSA::sortByRoll() {
    std::sort(a.begin(), a.end(), [](const Student& x, const Student& y){
        return x.roll < y.roll;
    });
}

int StudentDSA::binarySearchRoll(int roll) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid].roll == roll) return mid;
        if (a[mid].roll < roll) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

bool StudentDSA::addStudent(int roll, const std::string& name, int marks) {
    sortByRoll();
    if (binarySearchRoll(roll) != -1) return false;

    a.push_back(Student{roll, name, marks});
    save();
    return true;
}

bool StudentDSA::deleteStudent(int roll) {
    sortByRoll();
    int idx = binarySearchRoll(roll);
    if (idx == -1) return false;

    a.erase(a.begin() + idx);
    save();
    return true;
}

const Student* StudentDSA::searchStudent(int roll) {
    sortByRoll();
    int idx = binarySearchRoll(roll);
    if (idx == -1) return nullptr;
    return &a[idx];
}

void StudentDSA::displayAllSortedByRoll() const {
    if (a.empty()) {
        std::cout << "No students available.\n";
        return;
    }

    auto copy = a;
    std::sort(copy.begin(), copy.end(), [](const Student& x, const Student& y){
        return x.roll < y.roll;
    });

    std::cout << "Roll\tName\tMarks\tGrade\n";
    std::cout << "--------------------------------\n";
    for (const auto& s : copy) {
        std::cout << s.roll << "\t" << s.name << "\t" << s.marks << "\t" << s.grade() << "\n";
    }
}

void StudentDSA::sortByMarksDesc() {
    std::sort(a.begin(), a.end(), [](const Student& x, const Student& y){
        return x.marks > y.marks;
    });
}

void StudentDSA::sortByNameAsc() {
    std::sort(a.begin(), a.end(), [](const Student& x, const Student& y){
        return x.name < y.name;
    });
}

int StudentDSA::count() const {
    return (int)a.size();
}
