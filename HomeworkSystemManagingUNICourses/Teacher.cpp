#include "Teacher.h"
#include "SystemManager.h"
#include "Course.h"
#include "Assignment.h"
#include <iostream>

using namespace std;

Teacher::Teacher(const MyString firstName, const MyString lastName, size_t id, const MyString password)
    : User(firstName, lastName, id, password) {}

// Finds a course and checks that this teacher owns it. Prints an error and returns nullptr otherwise.
static Course* findOwnCourse(SystemManager& system, const MyString& courseName, size_t teacherId) {
    Course* course = system.findCourseByName(courseName);
    if (!course) {
        cout << "Course " << courseName.c_str() << " not found.\n";
        return nullptr;
    }
    if (course->getTeacherId() != teacherId) {
        cout << "You are not the teacher of " << courseName.c_str() << ".\n";
        return nullptr;
    }
    return course;
}

void Teacher::createCourse(SystemManager& system, const MyString& name, const MyString& enrollPassword) {
    if (system.findCourseByName(name)) {
        cout << "A course named " << name.c_str() << " already exists.\n";
        return;
    }
    system.AddCourse(Course(name, this->getId(), enrollPassword));
    cout << "Course " << name.c_str() << " created.\n";
}

void Teacher::createAssignment(SystemManager& system, const MyString& courseName, const MyString& assignmentName) {
    Course* course = findOwnCourse(system, courseName, getId());
    if (!course) return;

    if (!course->addAssignment(assignmentName)) {
        cout << "Assignment " << assignmentName.c_str() << " already exists in " << courseName.c_str() << ".\n";
        return;
    }
    cout << "Assignment " << assignmentName.c_str() << " created in " << courseName.c_str() << ".\n";
}

void Teacher::enrollStudent(SystemManager& system, const MyString& courseName, size_t studentId) {
    Course* course = findOwnCourse(system, courseName, getId());
    if (!course) return;

    User* student = system.getUserById(studentId);
    if (!student || student->getRole() != Role::Student) {
        cout << "No student with ID " << studentId << ".\n";
        return;
    }
    if (course->isStudentEnrolled(studentId)) {
        cout << "Student " << studentId << " is already in " << courseName.c_str() << ".\n";
        return;
    }

    course->enrollStudent(studentId);
    student->receiveMessage(Mail(getFirstName() + " " + getLastName(),
        getFirstName() + " " + getLastName() + " added you to " + courseName + "."));
    cout << "Student with ID " << studentId << " added to course " << courseName.c_str() << ".\n";
}

void Teacher::setEnrollmentPassword(SystemManager& system, const MyString& courseName, const MyString& password) {
    Course* course = findOwnCourse(system, courseName, getId());
    if (!course) return;

    course->setPassword(password);
    cout << "Password set for course " << courseName.c_str() << ".\n";
}

void Teacher::gradeAssignment(SystemManager& system, const MyString& courseName, const MyString& assignmentName, size_t studentId, double grade) {
    Course* course = findOwnCourse(system, courseName, getId());
    if (!course) return;

    Assignment* assignment = course->getAssignmentByName(assignmentName);
    if (!assignment) {
        cout << "Assignment " << assignmentName.c_str() << " not found.\n";
        return;
    }
    if (!course->isStudentEnrolled(studentId)) {
        cout << "Student " << studentId << " is not enrolled in this course.\n";
        return;
    }
    if (!assignment->hasAnswerFrom(studentId)) {
        cout << "Student " << studentId << " has not submitted this assignment.\n";
        return;
    }
    if (grade < 2 || grade > 6) {
        cout << "Grade must be between 2 and 6.\n";
        return;
    }

    assignment->addOrUpdateGrade(studentId, grade);

    User* student = system.getUserById(studentId);
    if (student) {
        MyString message = MyString("Your assignment ") + assignmentName + " in " + courseName
            + " was graded: " + MyString::fromDouble(grade);
        student->receiveMessage(Mail(getFirstName() + " " + getLastName(), message));
    }
    cout << "Assignment graded.\n";
}

void Teacher::sendMessageToCourseStudents(SystemManager& system, const MyString& courseName, const MyString& message) {
    Course* course = findOwnCourse(system, courseName, getId());
    if (!course) return;

    for (size_t i = 0; i < course->getStudentCount(); ++i) {
        User* student = system.getUserById(course->getStudentIdAt(i));
        if (student) {
            student->receiveMessage(Mail(getFirstName() + " " + getLastName(), message));
        }
    }
    cout << "Message sent to " << course->getStudentCount() << " student(s).\n";
}

void Teacher::viewAnswers(SystemManager& system, const MyString& courseName, const MyString& assignmentName) {
    Course* course = findOwnCourse(system, courseName, getId());
    if (!course) return;

    const Assignment* assignment = course->getAssignmentByName(assignmentName);
    if (!assignment) {
        cout << "Assignment " << assignmentName.c_str() << " not found.\n";
        return;
    }

    cout << "Answers for assignment " << assignmentName.c_str() << ":\n";
    assignment->printAnswers();
}

Role Teacher::getRole() const {
    return Role::Teacher;
}
