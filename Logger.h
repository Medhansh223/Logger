#pragma once

#include <chrono>
#include <string>
#include "enums/LogLevel.h"
#include "model/LogMessage.h"
#include "handlers/LogHandler.h"
#include "LogHandlerConfiguration.h"

using namespace std;

class Logger {
private:
    LogHandler* handlerChain;
    LogHandlerConfiguration config;
    static Logger* instance;

    Logger() {
        handlerChain = config.build();
    }

public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    ~Logger() {}

    static Logger* getInstance() {
        if(instance == nullptr) {
            instance = new Logger();
        }
        return instance;
    }

    void addAppenderForLevel(LogLevel level, LogAppender* appender) {
        config.addAppenderForLevel(level, appender);
    }

    void log(LogLevel level, const string& message) {
        long long timestamp = chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()
        ).count();
        LogMessage msg(level, message, timestamp);
        handlerChain->handle(msg);
    }

    void debug(const string& msg) {
        log(LogLevel::DEBUG, msg);
    }

    void info(const string& msg)  {
        log(LogLevel::INFO, msg);
    }

    void warn(const string& msg)  {
        log(LogLevel::WARN, msg);
    }

    void error(const string& msg) {
        log(LogLevel::ERROR, msg);
    }
    
    void fatal(const string& msg) {
        log(LogLevel::FATAL, msg);
    }
};

Logger* Logger::instance = nullptr;
