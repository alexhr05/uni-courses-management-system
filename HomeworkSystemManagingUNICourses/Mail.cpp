#include "Mail.h"

Mail::Mail() : senderName(""), content(""), timestamp(time(nullptr)) {}

Mail::Mail(const MyString& senderName, const MyString& content)
    : senderName(senderName), content(content), timestamp(time(nullptr)) {
}

Mail::Mail(const MyString& senderName, const MyString& content, time_t timestamp)
    : senderName(senderName), content(content), timestamp(timestamp) {
}

MyString Mail::getSenderName() const {
    return senderName;
}

MyString Mail::getContent() const {
    return content;
}

time_t Mail::getTimestamp() const {
    return timestamp;
}

MyString Mail::getFormattedTimestamp() const {
    tm localTime{};
    localtime_s(&localTime, &timestamp);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%H:%M %d.%m.%Y", &localTime);
    return MyString(buffer);
}
