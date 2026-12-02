#pragma once
#include "MyString.h"
#include "Assignment.h"

class Course {
    MyString name;
    MyString enrollPassword;
    size_t teacherId; // ID на преподавателя, който води курса

    size_t* studentIds;   // Масив от ID на записаните студенти
    size_t studentCount;

    Assignment* assignments;
    size_t assignmentCount;

    void copyFrom(const Course& other);
    void free();

public:
    Course();
    Course(const MyString& name, size_t teacherId, const MyString& password);
    Course(const Course& other);
    Course& operator=(const Course& other);
    ~Course();

    const MyString& getName() const;
    const MyString& getPassword() const;
    size_t getTeacherId() const;

    void setPassword(const MyString& newPassword);
    const MyString& getEnrollmentPassword() const;

    void enrollStudent(size_t studentId);
    const size_t* getStudentIds() const;
    size_t getStudentIdAt(size_t index) const;
    size_t getStudentCount() const;
    void printStudents() const;
    bool isStudentEnrolled(size_t id) const;

    // Returns false if an assignment with that name already exists.
    bool addAssignment(const MyString& assignmentName);
    void addAssignment(const Assignment& assignment);
    Assignment* getAssignmentByName(const MyString& name);
    size_t getAssignmentCount() const;
    Assignment* getAssignmentAt(size_t index);
    const Assignment* getAssignmentAt(size_t index) const;
};
