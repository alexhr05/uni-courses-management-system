// Main.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
#include <sstream>
#include "SystemManager.h"

using namespace std;

int main() {
    SystemManager system;
    system.loadAll();

    cout << "University courses system. Type 'help' for a list of commands.\n";

    User* loggedUser = nullptr;
    MyString line;

    while (true) {
        cout << "> ";
        if (!cin) break;
        line.readFromStream(cin);
        if (!cin && line.size() == 0) break; // end of input

        istringstream args(line.c_str());
        MyString command;
        if (!(args >> command)) continue; // empty line

        if (command.equals("exit")) {
            break;
        }
        else if (command.equals("login")) {
            if (loggedUser) {
                cout << "You are already logged in. Logout first.\n";
                continue;
            }
            size_t id;
            MyString password;
            if (!(args >> id >> password)) {
                cout << "Usage: login <id> <password>\n";
                continue;
            }

            loggedUser = system.login(id, password);
            if (loggedUser) {
                cout << "Login successful!\n";
                cout << loggedUser->getFirstName().c_str() << " " << loggedUser->getLastName().c_str()
                    << " | " << loggedUser->getRole() << " | "
                    << loggedUser->getId() << "\n";
            }
            else {
                cout << "Invalid credentials.\n";
            }
        }
        else if (command.equals("register")) {
            if (loggedUser) {
                cout << "You are already logged in. Logout first.\n";
                continue;
            }
            MyString firstName, lastName, password, extra;
            if (!(args >> firstName >> lastName >> password) || (args >> extra)) {
                cout << "Usage: register <firstName> <lastName> <password>\n";
                continue;
            }
            size_t newId = system.addStudent(firstName, lastName, password);
            system.saveAll();
            cout << "Registered student " << firstName.c_str() << " " << lastName.c_str()
                << " with ID " << newId << ". Use 'login " << newId << " <password>' to log in.\n";
        }
        else if (command.equals("logout")) {
            if (loggedUser) {
                cout << "Logged out.\n";
                loggedUser = nullptr;
            }
            else {
                cout << "You are not logged in.\n";
            }
        }
        else if (command.equals("help") && !loggedUser) {
            SystemManager::printHelp(nullptr);
        }
        else if (loggedUser) {
            system.executeCommand(command, args, loggedUser);
            // Save after every command, so nothing is lost if the window is closed.
            system.saveAll();
        }
        else {
            cout << "Please login first.\n";
        }
    }

    system.saveAll();
    cout << "Bye!\n";
    return 0;
}
