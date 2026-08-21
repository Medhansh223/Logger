#pragma once

#include "../model/LogMessage.h"

using namespace std;

class LogAppender {
public:
    virtual ~LogAppender() = default;
    virtual void append(LogMessage message) = 0;
};
