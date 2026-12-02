#pragma once
#include "User.h"
#include "MyString.h"

class SystemManager; // forward declaration – avoids a circular #include

class Student : public User {
public:
    Student(const MyString firstName, const MyString lastName, size_t id, const MyString password);

    void selfEnrollInCourse(SystemManager& system, const MyString& courseName, const MyString& password);
    void submitAssignment(SystemManager& system, const MyString& courseName, const MyString& assignmentName, const MyString& answer);
    // Prints the student's grades from all courses they are enrolled in.
    void viewGrades(const SystemManager& system) const;
    Role getRole() const override;
};
