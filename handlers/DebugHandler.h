#pragma once

#include "LogHandler.h"

using namespace std;

class DebugHandler : public LogHandler {
protected:
    bool canHandle(LogLevel level) override {
        return level == LogLevel::DEBUG;
    }
};
