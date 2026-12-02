#pragma once
#include <ctime>
#include "MyString.h"

class Mail {
private:
    MyString senderName;
    MyString content;
    time_t timestamp;

public:
    Mail();
    Mail(const MyString& senderName, const MyString& content);
    Mail(const MyString& senderName, const MyString& content, time_t timestamp);

    MyString getSenderName() const;
    MyString getContent() const;
    time_t getTimestamp() const;
    MyString getFormattedTimestamp() const;
};
