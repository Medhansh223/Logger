#pragma once

#include "enums/LogLevel.h"
#include "appenders/LogAppender.h"
#include "handlers/LogHandler.h"
#include "handlers/DebugHandler.h"
#include "handlers/InfoHandler.h"
#include "handlers/WarnHandler.h"
#include "handlers/ErrorHandler.h"
#include "handlers/FatalHandler.h"

using namespace std;

class LogHandlerConfiguration {
private:
    LogHandler* debug;
    LogHandler* info;
    LogHandler* warn;
    LogHandler* error;
    LogHandler* fatal;

public:
    LogHandlerConfiguration() {
        debug = new DebugHandler();
        info = new InfoHandler();
        warn = new WarnHandler();
        error = new ErrorHandler();
        fatal = new FatalHandler();
    }

    ~LogHandlerConfiguration() {
        delete debug;
        delete info;
        delete warn;
        delete error;
        delete fatal;
    }

    LogHandler* build() {
        debug->setNext(info);
        info->setNext(warn);
        warn->setNext(error);
        error->setNext(fatal);
        return debug;
    }

    void addAppenderForLevel(LogLevel level, LogAppender* appender) {
        switch (level) {
            case LogLevel::DEBUG:
                debug->subscribe(appender);
                break;
            case LogLevel::INFO:
                info->subscribe(appender);
                break;
            case LogLevel::WARN:
                warn->subscribe(appender);
                break;
            case LogLevel::ERROR:
                error->subscribe(appender);
                break;
            case LogLevel::FATAL:
                fatal->subscribe(appender);
                break;
            default:
                break;
        }
    }
};
