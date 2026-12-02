#include "Assignment.h"
#include <iostream>
#include <cstdlib>

Assignment::Assignment()
    : studentIds(nullptr), answers(nullptr), answerCount(0), grades(nullptr), gradeCount(0) {}

Assignment::Assignment(const MyString& name)
    : name(name), studentIds(nullptr), answers(nullptr), answerCount(0), grades(nullptr), gradeCount(0) {}

Assignment::Assignment(const Assignment& other)
    : studentIds(nullptr), answers(nullptr), answerCount(0), grades(nullptr), gradeCount(0) {
    copyFrom(other);
}

Assignment& Assignment::operator=(const Assignment& other) {
    if (this != &other) {
        free();
        copyFrom(other);
    }
    return *this;
}

Assignment::~Assignment() {
    free();
}

void Assignment::copyFrom(const Assignment& other) {
    name = other.name;

    answerCount = other.answerCount;
    studentIds = new size_t[answerCount];
    answers = new MyString[answerCount];
    for (size_t i = 0; i < answerCount; i++) {
        studentIds[i] = other.studentIds[i];
        answers[i] = other.answers[i];
    }

    gradeCount = other.gradeCount;
    grades = new GradeEntry[gradeCount];
    for (size_t i = 0; i < gradeCount; i++) {
        grades[i] = other.grades[i];
    }
}

void Assignment::free() {
    delete[] studentIds;
    delete[] answers;
    delete[] grades;
    studentIds = nullptr;
    answers = nullptr;
    grades = nullptr;
    answerCount = 0;
    gradeCount = 0;
}

const MyString& Assignment::getName() const {
    return name;
}

void Assignment::addAnswer(size_t studentId, const MyString& answer) {
    for (size_t i = 0; i < answerCount; i++) {
        if (studentIds[i] == studentId) {
            answers[i] = answer;
            return;
        }
    }

    size_t* newIds = new size_t[answerCount + 1];
    MyString* newAnswers = new MyString[answerCount + 1];
    for (size_t i = 0; i < answerCount; i++) {
        newIds[i] = studentIds[i];
        newAnswers[i] = answers[i];
    }
    newIds[answerCount] = studentId;
    newAnswers[answerCount] = answer;

    delete[] studentIds;
    delete[] answers;
    studentIds = newIds;
    answers = newAnswers;
    answerCount++;
}

void Assignment::printAnswers() const {
    if (answerCount == 0) {
        std::cout << "No submissions yet.\n";
        return;
    }
    for (size_t i = 0; i < answerCount; i++) {
        std::cout << "Student ID: " << studentIds[i] << "; Answer: " << answers[i].c_str();
        double grade = getGradeByStudentId(studentIds[i]);
        if (grade >= 0) {
            std::cout << "; Grade: " << MyString::fromDouble(grade).c_str();
        }
        std::cout << '\n';
    }
}

size_t Assignment::getAnswerCount() const {
    return answerCount;
}

size_t Assignment::getAnswerStudentIdAt(size_t index) const {
    return studentIds[index];
}

const MyString& Assignment::getAnswerAt(size_t index) const {
    return answers[index];
}

bool Assignment::hasAnswerFrom(size_t studentId) const {
    for (size_t i = 0; i < answerCount; i++) {
        if (studentIds[i] == studentId) return true;
    }
    return false;
}

void Assignment::addOrUpdateGrade(size_t studentId, double grade) {
    for (size_t i = 0; i < gradeCount; i++) {
        if (grades[i].studentId == studentId) {
            grades[i].grade = grade;
            return;
        }
    }

    GradeEntry* newGrades = new GradeEntry[gradeCount + 1];
    for (size_t i = 0; i < gradeCount; i++)
        newGrades[i] = grades[i];
    newGrades[gradeCount].studentId = studentId;
    newGrades[gradeCount].grade = grade;

    delete[] grades;
    grades = newGrades;
    gradeCount++;
}

double Assignment::getGradeByStudentId(size_t studentId) const {
    for (size_t i = 0; i < gradeCount; i++) {
        if (grades[i].studentId == studentId)
            return grades[i].grade;
    }
    return -1; // Няма намерен резултат
}

size_t Assignment::getGradeCount() const {
    return gradeCount;
}

const GradeEntry& Assignment::getGradeEntryAt(size_t index) const {
    if (index >= gradeCount) {
        std::cerr << "Invalid index in getGradeEntryAt\n";
        std::exit(1);
    }
    return grades[index];
}
