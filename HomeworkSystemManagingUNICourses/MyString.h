#pragma once
#include <iostream>

class MyString {
private:
	char* data;
	size_t length;

public:
	MyString();
	MyString(const char* str);
	MyString(const MyString& other);
	MyString& operator=(const MyString& other);
	~MyString();

	size_t size() const;
	char& operator[](size_t index);
	const char& operator[](size_t index) const;
	MyString operator+(const MyString& other) const;
	const char* c_str() const;

	bool equals(const MyString& other) const;
	static MyString fromDouble(double number);
	static MyString fromSizeT(size_t number);

	// Reads the rest of the current line (including spaces).
	void readFromStream(std::istream& in);
};

// Reads a single word (up to whitespace), like std::cin >> std::string.
std::istream& operator>>(std::istream& in, MyString& str);
std::ostream& operator<<(std::ostream& out, const MyString& str);
