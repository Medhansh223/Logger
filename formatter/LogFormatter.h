#pragma once

#include <string>
#include "../model/LogMessage.h"

using namespace std;

class LogFormatter {
public:
    virtual ~LogFormatter() = default;
    virtual void format(LogMessage message) = 0;
};
