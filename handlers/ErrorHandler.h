#pragma once

#include "LogHandler.h"

using namespace std;

class ErrorHandler : public LogHandler {
protected:
    bool canHandle(LogLevel level) override {
        return level == LogLevel::ERROR;
    }
};
