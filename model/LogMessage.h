#pragma once

#include <string>
#include "../enums/LogLevel.h"

using namespace std;

class LogMessage {
private:
    LogLevel level;
    string message;
    long long timestamp;

public:
    LogMessage(LogLevel level, const string& message, long long timestamp) {
        this->level = level;
        this->message = message;
        this->timestamp = timestamp;
    }

    LogLevel getLevel() const {
        return level;
    }

    string getMessage() const {
        return message;
    }

    long long getTimestamp() const {
        return timestamp;
    }
};
