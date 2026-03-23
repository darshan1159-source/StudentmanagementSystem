#ifndef STUDENT_H
#define STUDENT_H

#include <string>

struct Student {
    int roll;
    std::string name;
    int marks;

    char grade() const;
};

#endif
