#pragma once
#include "User.h"
#include "MyString.h"

class Admin : public User {
public:
	Admin(const MyString firstName, const MyString lastName, size_t userId, const MyString password);

	void sendGlobalMessage(const MyString& content, User** allUsers, size_t userCount);
	Role getRole() const override;
};
