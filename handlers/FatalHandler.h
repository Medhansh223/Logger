#pragma once

#include "LogHandler.h"

using namespace std;

class FatalHandler : public LogHandler {
protected:
    bool canHandle(LogLevel level) override {
        return level == LogLevel::FATAL;
    }
};
