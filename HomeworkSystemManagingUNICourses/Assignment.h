#pragma once
#include "MyString.h"

struct GradeEntry {
    size_t studentId = 0;
    double grade = 0;
};

class Assignment {
private:
    MyString name;

    // Submitted answers: answers[i] belongs to studentIds[i]
    size_t* studentIds;
    MyString* answers;
    size_t answerCount;

    GradeEntry* grades;
    size_t gradeCount;

    void copyFrom(const Assignment& other);
    void free();

public:
    Assignment();
    Assignment(const MyString& name);
    Assignment(const Assignment& other);
    Assignment& operator=(const Assignment& other);
    ~Assignment();

    const MyString& getName() const;

    // Adds an answer, or replaces the student's previous answer.
    void addAnswer(size_t studentId, const MyString& answer);
    void printAnswers() const;
    size_t getAnswerCount() const;
    size_t getAnswerStudentIdAt(size_t index) const;
    const MyString& getAnswerAt(size_t index) const;
    bool hasAnswerFrom(size_t studentId) const;

    void addOrUpdateGrade(size_t studentId, double grade);
    // Returns -1 when the student has no grade.
    double getGradeByStudentId(size_t studentId) const;
    size_t getGradeCount() const;
    const GradeEntry& getGradeEntryAt(size_t index) const;
};
