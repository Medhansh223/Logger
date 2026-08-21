#pragma once

#include "LogHandler.h"

using namespace std;

class InfoHandler : public LogHandler {
protected:
    bool canHandle(LogLevel level) override {
        return level == LogLevel::INFO;
    }
};
