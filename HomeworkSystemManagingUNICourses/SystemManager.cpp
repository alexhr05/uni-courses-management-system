#include "SystemManager.h"
#include <fstream>
#include <limits>

using namespace std;

static const char USERS_FILE[] = "Users.txt";
static const char COURSES_FILE[] = "Courses.txt";
static const char MAILS_FILE[] = "Mails.txt";

// ---------- small input helpers ----------

// Skips the rest of the current line (used before reading a whole line after a number).
static void skipLine(istream& in) {
	in.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads everything left on the line (with spaces). Returns false if nothing is left.
static bool readRest(istream& in, MyString& out) {
	in >> ws;
	out.readFromStream(in);
	return out.size() > 0;
}

// ---------- lifetime ----------

SystemManager::SystemManager() : courses(nullptr), courseCount(0), users(nullptr), userCount(0), nextUserId(1) {}

SystemManager::~SystemManager() {
	freeCourses();
	freeUsers();
}

void SystemManager::freeUsers() {
	for (size_t i = 0; i < userCount; i++) {
		delete users[i];
	}
	delete[] users;
	users = nullptr;
	userCount = 0;
}

void SystemManager::freeCourses() {
	delete[] courses;
	courses = nullptr;
	courseCount = 0;
}

// ---------- users ----------

void SystemManager::addUser(User* user) {
	User** newUsers = new User * [userCount + 1];
	for (size_t i = 0; i < userCount; i++) {
		newUsers[i] = users[i];
	}
	newUsers[userCount] = user;
	delete[] users;
	users = newUsers;
	userCount++;

	if (user->getId() >= nextUserId) {
		nextUserId = user->getId() + 1;
	}
}

User* SystemManager::getUserById(size_t id) const {
	for (size_t i = 0; i < userCount; ++i) {
		if (users[i]->getId() == id) {
			return users[i];
		}
	}
	return nullptr;
}

size_t SystemManager::getUserCount() const {
	return userCount;
}

User** SystemManager::getUsers() const {
	return users;
}

User* SystemManager::login(size_t id, const MyString& password) {
	User* user = getUserById(id);
	if (user && user->getPassword().equals(password)) {
		return user;
	}
	return nullptr;
}

size_t SystemManager::addTeacher(const MyString& firstName, const MyString& lastName, const MyString& password) {
	size_t newId = generateNextUserId();
	addUser(new Teacher(firstName, lastName, newId, password));
	return newId;
}

size_t SystemManager::addStudent(const MyString& firstName, const MyString& lastName, const MyString& password) {
	size_t newId = generateNextUserId();
	addUser(new Student(firstName, lastName, newId, password));
	return newId;
}

size_t SystemManager::generateNextUserId() {
	return nextUserId++;
}

bool SystemManager::isAdmin(const User* user) const {
	return user && user->getRole() == Role::Admin;
}

bool SystemManager::isTeacher(const User* user) const {
	return user && user->getRole() == Role::Teacher;
}

bool SystemManager::isStudent(const User* user) const {
	return user && user->getRole() == Role::Student;
}

// ---------- courses ----------

void SystemManager::AddCourse(const Course& course) {
	Course* newCourses = new Course[courseCount + 1];
	for (size_t i = 0; i < courseCount; i++) {
		newCourses[i] = courses[i];
	}
	newCourses[courseCount] = course;
	delete[] courses;
	courses = newCourses;
	courseCount++;
}

void SystemManager::printAllCourses() const {
	if (courseCount == 0) {
		cout << "No courses yet.\n";
		return;
	}
	for (size_t i = 0; i < courseCount; i++) {
		cout << "Course: " << courses[i].getName().c_str();
		User* teacher = getUserById(courses[i].getTeacherId());
		if (teacher) {
			cout << " (teacher: " << teacher->getFirstName().c_str() << " " << teacher->getLastName().c_str() << ")";
		}
		cout << '\n';
	}
}

Course* SystemManager::findCourseByName(const MyString& name) {
	for (size_t i = 0; i < courseCount; i++) {
		if (courses[i].getName().equals(name)) {
			return &courses[i];
		}
	}
	return nullptr;
}

size_t SystemManager::getCourseCount() const {
	return courseCount;
}

const Course& SystemManager::getCourseAt(size_t index) const {
	return courses[index];
}

// ---------- files ----------
// Users.txt:   <count>, then one line per user: <role> <id> <firstName> <lastName> <password>
// Courses.txt: see saveCoursesToFile
// Mails.txt:   see saveMailsToFile

void SystemManager::loadUsersFromFile() {
	ifstream file(USERS_FILE);
	if (file.is_open()) {
		size_t count = 0;
		file >> count;
		for (size_t i = 0; i < count; ++i) {
			size_t role, id;
			MyString fName, lName, pass;
			if (!(file >> role >> id >> fName >> lName >> pass)) {
				cout << "Warning: " << USERS_FILE << " is corrupted, read " << i << " of " << count << " users.\n";
				break;
			}
			if (getUserById(id)) continue; // duplicate id – skip

			if (role == (size_t)Role::Admin)
				addUser(new Admin(fName, lName, id, pass));
			else if (role == (size_t)Role::Teacher)
				addUser(new Teacher(fName, lName, id, pass));
			else if (role == (size_t)Role::Student)
				addUser(new Student(fName, lName, id, pass));
		}
	}

	// There must always be an admin, otherwise nobody can create users.
	bool hasAdmin = false;
	for (size_t i = 0; i < userCount; i++) {
		if (isAdmin(users[i])) hasAdmin = true;
	}
	if (!hasAdmin) {
		addUser(new Admin("Admin", "Admin", 0, "0000"));
		cout << "No admin found - created default admin (ID 0, password 0000).\n";
	}
}

void SystemManager::saveUsersToFile() const {
	ofstream file(USERS_FILE);
	if (!file.is_open()) {
		cout << "Failed to save users.\n";
		return;
	}
	file << userCount << '\n';
	for (size_t i = 0; i < userCount; ++i) {
		file << (size_t)users[i]->getRole() << ' '
			<< users[i]->getId() << ' '
			<< users[i]->getFirstName().c_str() << ' '
			<< users[i]->getLastName().c_str() << ' '
			<< users[i]->getPassword().c_str() << '\n';
	}
}

/*
Courses.txt format:
<courseCount>
for each course:
	<name>
	<teacherId>
	<enroll password (may be an empty line)>
	<studentCount> <id1> <id2> ...
	<assignmentCount>
	for each assignment:
		<name>
		<answerCount>
		for each answer:  <studentId>  then  <answer text on its own line>
		<gradeCount>
		for each grade:   <studentId> <grade>
*/
void SystemManager::saveCoursesToFile() const {
	ofstream file(COURSES_FILE);
	if (!file.is_open()) {
		cout << "Failed to save courses.\n";
		return;
	}

	file << courseCount << '\n';
	for (size_t i = 0; i < courseCount; ++i) {
		const Course& c = courses[i];
		file << c.getName().c_str() << '\n'
			<< c.getTeacherId() << '\n'
			<< c.getEnrollmentPassword().c_str() << '\n';

		file << c.getStudentCount();
		for (size_t j = 0; j < c.getStudentCount(); ++j) {
			file << ' ' << c.getStudentIdAt(j);
		}
		file << '\n';

		file << c.getAssignmentCount() << '\n';
		for (size_t k = 0; k < c.getAssignmentCount(); ++k) {
			const Assignment* a = c.getAssignmentAt(k);
			file << a->getName().c_str() << '\n';

			file << a->getAnswerCount() << '\n';
			for (size_t l = 0; l < a->getAnswerCount(); ++l) {
				file << a->getAnswerStudentIdAt(l) << '\n' << a->getAnswerAt(l).c_str() << '\n';
			}

			file << a->getGradeCount() << '\n';
			for (size_t l = 0; l < a->getGradeCount(); ++l) {
				const GradeEntry& entry = a->getGradeEntryAt(l);
				file << entry.studentId << ' ' << entry.grade << '\n';
			}
		}
	}
}

void SystemManager::loadCoursesFromFile() {
	ifstream file(COURSES_FILE);
	if (!file.is_open()) return;

	size_t count = 0;
	file >> count;
	skipLine(file);

	for (size_t i = 0; i < count && file; ++i) {
		MyString name, password;
		size_t teacherId = 0;

		name.readFromStream(file);
		file >> teacherId;
		skipLine(file);
		password.readFromStream(file);

		Course course(name, teacherId, password);

		size_t studentCount = 0;
		file >> studentCount;
		for (size_t j = 0; j < studentCount; ++j) {
			size_t studentId;
			file >> studentId;
			course.enrollStudent(studentId);
		}

		size_t assignmentCount = 0;
		file >> assignmentCount;
		skipLine(file);

		for (size_t j = 0; j < assignmentCount && file; ++j) {
			MyString aName;
			aName.readFromStream(file);
			Assignment assignment(aName);

			size_t answerCount = 0;
			file >> answerCount;
			for (size_t k = 0; k < answerCount; ++k) {
				size_t studentId;
				MyString answer;
				file >> studentId;
				skipLine(file);
				answer.readFromStream(file);
				assignment.addAnswer(studentId, answer);
			}

			size_t gradeCount = 0;
			file >> gradeCount;
			for (size_t k = 0; k < gradeCount; ++k) {
				size_t studentId;
				double grade;
				file >> studentId >> grade;
				assignment.addOrUpdateGrade(studentId, grade);
			}
			skipLine(file);

			course.addAssignment(assignment);
		}

		if (!file) {
			cout << "Warning: " << COURSES_FILE << " is corrupted, some courses were not loaded.\n";
			break;
		}
		AddCourse(course);
	}
}

/*
Mails.txt format:
<number of users with mail>
for each such user:
	<userId> <mailCount>
	for each mail:  <timestamp>  then  <sender line>  then  <content line>
*/
void SystemManager::saveMailsToFile() const {
	ofstream file(MAILS_FILE);
	if (!file.is_open()) {
		cout << "Failed to save mails.\n";
		return;
	}

	size_t usersWithMail = 0;
	for (size_t i = 0; i < userCount; ++i) {
		if (users[i]->getInboxCount() > 0) usersWithMail++;
	}
	file << usersWithMail << '\n';

	for (size_t i = 0; i < userCount; ++i) {
		const User* user = users[i];
		if (user->getInboxCount() == 0) continue;

		file << user->getId() << ' ' << user->getInboxCount() << '\n';
		for (size_t j = 0; j < user->getInboxCount(); j++) {
			const Mail& mail = user->getInbox(j);
			file << (long long)mail.getTimestamp() << '\n'
				<< mail.getSenderName().c_str() << '\n'
				<< mail.getContent().c_str() << '\n';
		}
	}
}

void SystemManager::loadMailsFromFile() {
	ifstream file(MAILS_FILE);
	if (!file.is_open()) return;

	size_t usersWithMail = 0;
	file >> usersWithMail;

	for (size_t i = 0; i < usersWithMail && file; ++i) {
		size_t id = 0, count = 0;
		file >> id >> count;

		User* user = getUserById(id);
		for (size_t j = 0; j < count && file; ++j) {
			long long timestamp = 0;
			MyString sender, content;
			file >> timestamp;
			skipLine(file);
			sender.readFromStream(file);
			content.readFromStream(file);
			if (user) {
				user->receiveMessage(Mail(sender, content, (time_t)timestamp));
			}
		}
	}
}

void SystemManager::loadAll() {
	loadUsersFromFile();
	loadCoursesFromFile();
	loadMailsFromFile();
}

void SystemManager::saveAll() const {
	saveUsersToFile();
	saveCoursesToFile();
	saveMailsToFile();
}

// ---------- commands ----------

void SystemManager::printHelp(const User* user) {
	cout << "Commands:\n"
		"  login <id> <password>\n"
		"  register <firstName> <lastName> <password>  - create a student account\n"
		"  logout\n"
		"  exit\n";
	if (!user) return;

	cout << "  mailbox                                   - show your messages\n"
		"  clear_mailbox                             - delete your messages\n"
		"  change_password <old> <new>\n"
		"  message <userId> <text...>                - send a message to a user\n"
		"  courses                                   - list all courses\n";

	switch (user->getRole()) {
	case Role::Admin:
		cout << "  add_teacher <firstName> <lastName> <password>\n"
			"  add_student <firstName> <lastName> <password>\n"
			"  message_all <text...>\n"
			"  users                                     - list all users\n";
		break;
	case Role::Teacher:
		cout << "  create_course <course> <enrollPassword>\n"
			"  add_to_course <course> <studentId>\n"
			"  assign_homework <course> <assignment>\n"
			"  set_enroll_password <course> <password>\n"
			"  message_students <course> <text...>\n"
			"  view_assignment_submissions <course> <assignment>\n"
			"  grade_assignment <course> <assignment> <studentId> <grade>\n";
		break;
	case Role::Student:
		cout << "  enroll <course> <password>\n"
			"  submit_assignment <course> <assignment> <answer...>\n"
			"  grades\n";
		break;
	}
}

void SystemManager::executeCommand(const MyString& command, istream& args, User* user) {
	if (executeCommonCommand(command, args, user)) return;

	switch (user->getRole()) {
	case Role::Admin:   executeAdminCommand(command, args, static_cast<Admin*>(user)); break;
	case Role::Teacher: executeTeacherCommand(command, args, static_cast<Teacher*>(user)); break;
	case Role::Student: executeStudentCommand(command, args, static_cast<Student*>(user)); break;
	}
}

bool SystemManager::executeCommonCommand(const MyString& command, istream& args, User* user) {
	if (command.equals("help")) {
		printHelp(user);
	}
	else if (command.equals("mailbox")) {
		user->printInbox();
	}
	else if (command.equals("clear_mailbox")) {
		user->clearInbox();
		cout << "Mailbox cleared.\n";
	}
	else if (command.equals("change_password")) {
		MyString oldPass, newPass;
		if (!(args >> oldPass >> newPass)) {
			cout << "Usage: change_password <old> <new>\n";
		}
		else if (!user->getPassword().equals(oldPass)) {
			cout << "Wrong password.\n";
		}
		else {
			user->changePassword(newPass);
			cout << "Password changed.\n";
		}
	}
	else if (command.equals("message")) {
		size_t id;
		MyString text;
		if (!(args >> id) || !readRest(args, text)) {
			cout << "Usage: message <userId> <text...>\n";
			return true;
		}
		User* receiver = getUserById(id);
		if (!receiver) {
			cout << "No user with ID " << id << ".\n";
			return true;
		}
		receiver->receiveMessage(Mail(user->getFirstName() + " " + user->getLastName(), text));
		cout << "Message sent.\n";
	}
	else if (command.equals("courses")) {
		printAllCourses();
	}
	else {
		return false;
	}
	return true;
}

void SystemManager::executeAdminCommand(const MyString& command, istream& args, Admin* admin) {
	if (command.equals("add_teacher") || command.equals("add_student")) {
		MyString firstName, lastName, password;
		if (!(args >> firstName >> lastName >> password)) {
			cout << "Usage: " << command.c_str() << " <firstName> <lastName> <password>\n";
			return;
		}
		bool teacher = command.equals("add_teacher");
		size_t newId = teacher ? addTeacher(firstName, lastName, password)
			: addStudent(firstName, lastName, password);
		cout << "Added " << (teacher ? "teacher " : "student ") << firstName.c_str() << " " << lastName.c_str()
			<< " with ID " << newId << "!\n";
	}
	else if (command.equals("message_all")) {
		MyString message;
		if (!readRest(args, message)) {
			cout << "Usage: message_all <text...>\n";
			return;
		}
		admin->sendGlobalMessage(message, users, userCount);
		cout << "Message sent to all users.\n";
	}
	else if (command.equals("users")) {
		for (size_t i = 0; i < userCount; i++) {
			cout << users[i]->getId() << " | " << users[i]->getRole() << " | "
				<< users[i]->getFirstName().c_str() << " " << users[i]->getLastName().c_str() << '\n';
		}
	}
	else {
		cout << "Unknown command. Type 'help' for a list of commands.\n";
	}
}

void SystemManager::executeTeacherCommand(const MyString& command, istream& args, Teacher* teacher) {
	if (command.equals("create_course")) {
		MyString courseName, password;
		if (!(args >> courseName >> password)) {
			cout << "Usage: create_course <course> <enrollPassword>\n";
			return;
		}
		teacher->createCourse(*this, courseName, password);
	}
	else if (command.equals("add_to_course")) {
		MyString courseName;
		size_t studentId;
		if (!(args >> courseName >> studentId)) {
			cout << "Usage: add_to_course <course> <studentId>\n";
			return;
		}
		teacher->enrollStudent(*this, courseName, studentId);
	}
	else if (command.equals("assign_homework")) {
		MyString courseName, assignmentName;
		if (!(args >> courseName >> assignmentName)) {
			cout << "Usage: assign_homework <course> <assignment>\n";
			return;
		}
		teacher->createAssignment(*this, courseName, assignmentName);
	}
	else if (command.equals("set_enroll_password")) {
		MyString courseName, password;
		if (!(args >> courseName >> password)) {
			cout << "Usage: set_enroll_password <course> <password>\n";
			return;
		}
		teacher->setEnrollmentPassword(*this, courseName, password);
	}
	else if (command.equals("message_students")) {
		MyString courseName, message;
		if (!(args >> courseName) || !readRest(args, message)) {
			cout << "Usage: message_students <course> <text...>\n";
			return;
		}
		teacher->sendMessageToCourseStudents(*this, courseName, message);
	}
	else if (command.equals("view_assignment_submissions")) {
		MyString courseName, assignmentName;
		if (!(args >> courseName >> assignmentName)) {
			cout << "Usage: view_assignment_submissions <course> <assignment>\n";
			return;
		}
		teacher->viewAnswers(*this, courseName, assignmentName);
	}
	else if (command.equals("grade_assignment")) {
		MyString courseName, assignmentName;
		size_t studentId;
		double grade;
		if (!(args >> courseName >> assignmentName >> studentId >> grade)) {
			cout << "Usage: grade_assignment <course> <assignment> <studentId> <grade>\n";
			return;
		}
		teacher->gradeAssignment(*this, courseName, assignmentName, studentId, grade);
	}
	else {
		cout << "Unknown command. Type 'help' for a list of commands.\n";
	}
}

void SystemManager::executeStudentCommand(const MyString& command, istream& args, Student* student) {
	if (command.equals("enroll")) {
		MyString courseName, password;
		if (!(args >> courseName >> password)) {
			cout << "Usage: enroll <course> <password>\n";
			return;
		}
		student->selfEnrollInCourse(*this, courseName, password);
	}
	else if (command.equals("submit_assignment")) {
		MyString courseName, assignmentName, answer;
		if (!(args >> courseName >> assignmentName) || !readRest(args, answer)) {
			cout << "Usage: submit_assignment <course> <assignment> <answer...>\n";
			return;
		}
		student->submitAssignment(*this, courseName, assignmentName, answer);
	}
	else if (command.equals("grades")) {
		student->viewGrades(*this);
	}
	else {
		cout << "Unknown command. Type 'help' for a list of commands.\n";
	}
}
