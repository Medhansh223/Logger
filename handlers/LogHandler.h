#pragma once

#include <vector>
#include <mutex>
#include "../model/LogMessage.h"
#include "../enums/LogLevel.h"
#include "../appenders/LogAppender.h"

using namespace std;

class LogHandler {
protected:
    LogHandler* next = nullptr;
    vector<LogAppender*> appenders;
    mutex handlerMtx;

public:
    virtual ~LogHandler() {
        for (auto appender : appenders) {
            delete appender;
        }
        delete next;
    }

    void setNext(LogHandler* nextHandler) {
        next = nextHandler;
    }

    void subscribe(LogAppender* observer) {
        lock_guard<mutex> lock(handlerMtx);
        appenders.push_back(observer);
    }

    void notifyObservers(LogMessage message) {
        lock_guard<mutex> lock(handlerMtx);
        for (auto appender : appenders) {
            appender->append(message);
        }
    }

    void handle(LogMessage message) {
        if (canHandle(message.getLevel())) {
            notifyObservers(message);
        } else if (next != nullptr) {
            next->handle(message);
        }
    }

    virtual bool canHandle(LogLevel level) = 0;
};
