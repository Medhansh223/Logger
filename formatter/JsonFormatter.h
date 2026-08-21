#pragma once

#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>
#include <ctime>
#include "LogFormatter.h"
#include "../enums/LogLevel.h"

using namespace std;

class JsonFormatter : public LogFormatter {
private:
    string formatTime(long long timestamp) {
        time_t rawtime = timestamp / 1000;
        tm* timeinfo = localtime(&rawtime);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
        return string(buffer);
    }

public:
    void format(LogMessage message) override {
        string formattedTime = formatTime(message.getTimestamp());
        cout << "{\"timestamp\": " << formattedTime << ", \"level\": \""
            << logLevelToString(message.getLevel()) << "\", \"message\": \"" << message.getMessage() << "\"}";
    }
};
