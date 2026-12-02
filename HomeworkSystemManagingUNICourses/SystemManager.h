#pragma once
#include <iostream>
#include "Course.h"
#include "User.h"
#include "Admin.h"
#include "Teacher.h"
#include "Student.h"
#include "MyString.h"

class SystemManager {
private:
	Course* courses;
	size_t courseCount;

	User** users;
	size_t userCount;
	size_t nextUserId;

	void addUser(User* user);
	void freeUsers();
	void freeCourses();

	void executeAdminCommand(const MyString& command, std::istream& args, Admin* admin);
	void executeTeacherCommand(const MyString& command, std::istream& args, Teacher* teacher);
	void executeStudentCommand(const MyString& command, std::istream& args, Student* student);
	// Commands available to every logged-in user. Returns true if the command was handled.
	bool executeCommonCommand(const MyString& command, std::istream& args, User* user);

public:
	SystemManager();
	// The system owns its users through raw pointers; copying it is not needed, so it is disabled.
	SystemManager(const SystemManager& other) = delete;
	SystemManager& operator=(const SystemManager& other) = delete;
	~SystemManager();

	void AddCourse(const Course& course);
	void printAllCourses() const;
	Course* findCourseByName(const MyString& name);
	size_t getCourseCount() const;
	const Course& getCourseAt(size_t index) const;

	User* getUserById(size_t id) const;
	size_t getUserCount() const;
	User** getUsers() const;

	void loadUsersFromFile();
	void saveUsersToFile() const;

	void saveCoursesToFile() const;
	void loadCoursesFromFile();

	void saveMailsToFile() const;
	void loadMailsFromFile();

	void loadAll();
	void saveAll() const;

	User* login(size_t id, const MyString& password);
	size_t addTeacher(const MyString& firstName, const MyString& lastName, const MyString& password);
	size_t addStudent(const MyString& firstName, const MyString& lastName, const MyString& password);
	size_t generateNextUserId();

	bool isAdmin(const User* user) const;
	bool isTeacher(const User* user) const;
	bool isStudent(const User* user) const;

	// Runs one command (the rest of the line is in args) for the logged-in user.
	void executeCommand(const MyString& command, std::istream& args, User* user);
	static void printHelp(const User* user);
};
