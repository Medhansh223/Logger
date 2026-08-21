#pragma once

#include <iostream>
#include "LogAppender.h"
#include "../formatter/LogFormatter.h"

using namespace std;

class ConsoleAppender : public LogAppender {
private:
    LogFormatter* formatter;

public:
    ConsoleAppender(LogFormatter* fmt) : formatter(fmt) {}

    ~ConsoleAppender() override {
        delete formatter;
    }

    void append(LogMessage message) override {
        formatter->format(message);
    }
};
