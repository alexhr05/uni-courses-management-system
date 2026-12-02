#include "MyString.h"
#include <cstring>
#include <cstdio>
#include <limits>

using namespace std;

MyString::MyString() : length(0) {
    this->data = new char[1];
    this->data[0] = '\0';
}

MyString::MyString(const char* str) {
    if (!str) str = "";
    this->length = strlen(str);
    this->data = new char[length + 1];
    strcpy_s(data, length + 1, str);
}

MyString::MyString(const MyString& other) {
    this->length = other.length;
    this->data = new char[length + 1];
    strcpy_s(this->data, length + 1, other.data);
}

MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        char* newData = new char[other.length + 1];
        strcpy_s(newData, other.length + 1, other.data);
        delete[] this->data;
        this->data = newData;
        this->length = other.length;
    }
    return *this;
}

MyString::~MyString() {
    delete[] this->data;
}

size_t MyString::size() const {
    return this->length;
}

char& MyString::operator[](size_t index) {
    return this->data[index];
}

const char& MyString::operator[](size_t index) const {
    return this->data[index];
}

MyString MyString::operator+(const MyString& other) const {
    MyString result;
    delete[] result.data;
    result.length = length + other.length;
    result.data = new char[result.length + 1];

    strcpy_s(result.data, result.length + 1, this->data);
    strcat_s(result.data, result.length + 1, other.data);

    return result;
}

const char* MyString::c_str() const {
    return this->data;
}

bool MyString::equals(const MyString& other) const {
    return length == other.length && strcmp(data, other.data) == 0;
}

MyString MyString::fromDouble(double number) {
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%.2f", number);
    return MyString(buffer);
}

MyString MyString::fromSizeT(size_t number) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%zu", number);
    return MyString(buffer);
}

void MyString::readFromStream(std::istream& in) {
    const int MAX_LEN = 1024;
    char buffer[MAX_LEN];
    in.getline(buffer, MAX_LEN);
    if (in.fail() && !in.eof()) {
        // The line was longer than the buffer: keep what we read, drop the rest.
        in.clear();
        in.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    *this = buffer;
}

std::istream& operator>>(std::istream& in, MyString& str) {
    const int MAX_LEN = 1024;
    char buffer[MAX_LEN];
    in.width(MAX_LEN);
    if (in >> buffer) {
        str = buffer;
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const MyString& str) {
    return out << str.c_str();
}
