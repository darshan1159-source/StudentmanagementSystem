#include <iostream>
#include <limits>
#include "StudentDSA.h"

static void menu() {
    std::cout << "\n===== Student Management System (DSA in C++) =====\n";
    std::cout << "1) Add Student\n";
    std::cout << "2) Delete Student\n";
    std::cout << "3) Search Student (Binary Search)\n";
    std::cout << "4) Display All (Sorted by Roll)\n";
    std::cout << "5) Sort by Marks (DESC) and Display\n";
    std::cout << "6) Sort by Name (A-Z) and Display\n";
    std::cout << "7) Exit\n";
    std::cout << "Enter choice: ";
}

int main() {
    StudentDSA sms("students.txt");

    while (true) {
        menu();
        int choice;
        if (!(std::cin >> choice)) return 0;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            int roll, marks;
            std::string name;

            std::cout << "Roll: ";
            std::cin >> roll;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Name: ";
            std::getline(std::cin, name);

            std::cout << "Marks (0-100): ";
            std::cin >> marks;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (marks < 0 || marks > 100) {
                std::cout << "Marks must be 0 to 100.\n";
                continue;
            }

            if (!sms.addStudent(roll, name, marks)) {
                std::cout << "Roll already exists!\n";
            } else {
                std::cout << "Student added!\n";
            }
        }
        else if (choice == 2) {
            int roll;
            std::cout << "Enter roll to delete: ";
            std::cin >> roll;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!sms.deleteStudent(roll)) std::cout << "Student not found!\n";
            else std::cout << "Deleted!\n";
        }
        else if (choice == 3) {
            int roll;
            std::cout << "Enter roll to search: ";
            std::cin >> roll;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            const Student* s = sms.searchStudent(roll);
            if (!s) {
                std::cout << "Student not found!\n";
            } else {
                std::cout << "\n--- Found ---\n";
                std::cout << "Roll : " << s->roll << "\n";
                std::cout << "Name : " << s->name << "\n";
                std::cout << "Marks: " << s->marks << "\n";
                std::cout << "Grade: " << s->grade() << "\n";
            }
        }
        else if (choice == 4) {
            sms.displayAllSortedByRoll();
        }
        else if (choice == 5) {
            sms.sortByMarksDesc();
            std::cout << "Sorted by marks (DESC).\n";
            sms.displayAllSortedByRoll();
        }
        else if (choice == 6) {
            sms.sortByNameAsc();
            std::cout << "Sorted by name (A-Z).\n";
            sms.displayAllSortedByRoll();
        }
        else if (choice == 7) {
            std::cout << "Bye!\n";
            break;
        }
        else {
            std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
