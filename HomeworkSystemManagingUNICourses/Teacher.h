#pragma once
#include "User.h"
#include "MyString.h"

class SystemManager; // forward declaration – avoids a circular #include

class Teacher : public User {
public:
    Teacher(const MyString firstName, const MyString lastName, size_t id, const MyString password);

    // 1. Създаване на нов курс
    void createCourse(SystemManager& system, const MyString& courseName, const MyString& enrollPassword);

    // 2. Създаване на задание в курс
    void createAssignment(SystemManager& system, const MyString& courseName, const MyString& assignmentName);

    // 3. Записване на студент
    void enrollStudent(SystemManager& system, const MyString& courseName, size_t studentId);

    // 4. Задаване на парола за самозаписване
    void setEnrollmentPassword(SystemManager& system, const MyString& courseName, const MyString& newPassword);

    // 5. Оценяване на задания
    void gradeAssignment(SystemManager& system, const MyString& courseName, const MyString& assignmentName, size_t studentId, double grade);

    // 6. Изпращане на съобщения до студенти в курс
    void sendMessageToCourseStudents(SystemManager& system, const MyString& courseName, const MyString& message);

    // 7. Преглед на отговори
    void viewAnswers(SystemManager& system, const MyString& courseName, const MyString& assignmentName);

    Role getRole() const override;
};
