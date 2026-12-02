#include "Student.h"
#include "SystemManager.h"
#include "Course.h"
#include "Assignment.h"
#include <iostream>

using namespace std;

Student::Student(const MyString firstName, const MyString lastName, size_t id, const MyString password)
    : User(firstName, lastName, id, password) {}

void Student::selfEnrollInCourse(SystemManager& system, const MyString& courseName, const MyString& password) {
    Course* course = system.findCourseByName(courseName);
    if (!course) {
        cout << "Course " << courseName.c_str() << " not found.\n";
        return;
    }

    if (course->isStudentEnrolled(this->getId())) {
        cout << "Already enrolled in this course.\n";
        return;
    }

    if (course->getEnrollmentPassword().size() == 0 || !course->getEnrollmentPassword().equals(password)) {
        cout << "Incorrect password.\n";
        return;
    }

    course->enrollStudent(this->getId());
    cout << "Successfully enrolled in " << courseName.c_str() << ".\n";
}

void Student::submitAssignment(SystemManager& system, const MyString& courseName, const MyString& assignmentName, const MyString& answer) {
    Course* course = system.findCourseByName(courseName);
    if (!course) {
        cout << "Course " << courseName.c_str() << " not found.\n";
        return;
    }

    if (!course->isStudentEnrolled(this->getId())) {
        cout << "You are not enrolled in this course.\n";
        return;
    }

    Assignment* assignment = course->getAssignmentByName(assignmentName);
    if (!assignment) {
        cout << "Assignment " << assignmentName.c_str() << " not found.\n";
        return;
    }

    assignment->addAnswer(this->getId(), answer);
    cout << "Assignment submitted.\n";
}

void Student::viewGrades(const SystemManager& system) const {
    bool hasGrades = false;

    for (size_t i = 0; i < system.getCourseCount(); i++) {
        const Course& course = system.getCourseAt(i);
        if (!course.isStudentEnrolled(getId())) continue;

        for (size_t j = 0; j < course.getAssignmentCount(); ++j) {
            const Assignment* assignment = course.getAssignmentAt(j);
            double grade = assignment->getGradeByStudentId(getId());
            if (grade < 0) continue;

            User* teacher = system.getUserById(course.getTeacherId());
            cout << course.getName().c_str() << " | " << assignment->getName().c_str()
                << " | " << MyString::fromDouble(grade).c_str();
            if (teacher) {
                cout << " | " << teacher->getFirstName().c_str() << " " << teacher->getLastName().c_str();
            }
            cout << '\n';
            hasGrades = true;
        }
    }

    if (!hasGrades) {
        cout << "No grades available.\n";
    }
}

Role Student::getRole() const {
    return Role::Student;
}
