#include "Course.h"
#include <iostream>

using namespace std;

Course::Course()
    : name(""), enrollPassword(""), teacherId(0), studentIds(nullptr), studentCount(0),
      assignments(nullptr), assignmentCount(0) {}

Course::Course(const MyString& name, size_t teacherId, const MyString& password)
    : name(name), enrollPassword(password), teacherId(teacherId), studentIds(nullptr), studentCount(0),
      assignments(nullptr), assignmentCount(0) {}

Course::Course(const Course& other)
    : teacherId(0), studentIds(nullptr), studentCount(0), assignments(nullptr), assignmentCount(0) {
    copyFrom(other);
}

Course& Course::operator=(const Course& other) {
    if (this != &other) {
        free();
        copyFrom(other);
    }
    return *this;
}

Course::~Course() {
    free();
}

void Course::copyFrom(const Course& other) {
    name = other.name;
    teacherId = other.teacherId;
    enrollPassword = other.enrollPassword;

    studentCount = other.studentCount;
    studentIds = new size_t[studentCount];
    for (size_t i = 0; i < studentCount; i++) {
        studentIds[i] = other.studentIds[i];
    }

    assignmentCount = other.assignmentCount;
    assignments = new Assignment[assignmentCount];
    for (size_t i = 0; i < assignmentCount; i++) {
        assignments[i] = other.assignments[i];
    }
}

void Course::free() {
    delete[] studentIds;
    delete[] assignments;
    studentIds = nullptr;
    assignments = nullptr;
    studentCount = 0;
    assignmentCount = 0;
}

void Course::enrollStudent(size_t studentId) {
    if (isStudentEnrolled(studentId)) {
        return;
    }

    size_t* newList = new size_t[studentCount + 1];
    for (size_t i = 0; i < studentCount; i++) {
        newList[i] = studentIds[i];
    }
    newList[studentCount++] = studentId;

    delete[] studentIds;
    studentIds = newList;
}

void Course::printStudents() const {
    cout << "Students in " << name.c_str() << ":\n";
    for (size_t i = 0; i < studentCount; ++i)
        cout << " - Student ID: " << studentIds[i] << '\n';
}

const MyString& Course::getName() const {
    return name;
}

const MyString& Course::getPassword() const {
    return enrollPassword;
}

size_t Course::getTeacherId() const {
    return teacherId;
}

void Course::setPassword(const MyString& newPassword) {
    enrollPassword = newPassword;
}

const MyString& Course::getEnrollmentPassword() const {
    return enrollPassword;
}

bool Course::addAssignment(const MyString& assignmentName) {
    if (getAssignmentByName(assignmentName)) {
        return false;
    }
    addAssignment(Assignment(assignmentName));
    return true;
}

void Course::addAssignment(const Assignment& assignment) {
    Assignment* newAssignments = new Assignment[assignmentCount + 1];
    for (size_t i = 0; i < assignmentCount; i++) {
        newAssignments[i] = assignments[i];
    }
    newAssignments[assignmentCount] = assignment;

    delete[] assignments;
    assignments = newAssignments;
    assignmentCount++;
}

Assignment* Course::getAssignmentByName(const MyString& name) {
    for (size_t i = 0; i < assignmentCount; i++) {
        if (assignments[i].getName().equals(name)) {
            return &assignments[i];
        }
    }
    return nullptr;
}

const size_t* Course::getStudentIds() const {
    return studentIds;
}

size_t Course::getStudentIdAt(size_t index) const {
    return studentIds[index];
}

size_t Course::getStudentCount() const {
    return studentCount;
}

bool Course::isStudentEnrolled(size_t id) const {
    for (size_t i = 0; i < studentCount; i++) {
        if (studentIds[i] == id) {
            return true;
        }
    }
    return false;
}

size_t Course::getAssignmentCount() const {
    return assignmentCount;
}

Assignment* Course::getAssignmentAt(size_t index) {
    if (index >= assignmentCount) return nullptr;
    return &assignments[index];
}

const Assignment* Course::getAssignmentAt(size_t index) const {
    if (index >= assignmentCount) return nullptr;
    return &assignments[index];
}
