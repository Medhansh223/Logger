#pragma once

#include <fstream>
#include <mutex>
#include <stdexcept>
#include "LogAppender.h"
#include "../formatter/LogFormatter.h"

using namespace std;

class FileAppender : public LogAppender {
private:
    LogFormatter* formatter;
    ofstream writer;
    mutex mtx;

public:
    FileAppender(LogFormatter* fmt, const string& fileName) : formatter(fmt) {
        writer.open(fileName, ios::app); // means append mode, so new logs are added at the end instead of deleting old ones.
        if (!writer.is_open()) {
            throw runtime_error("Failed to open log file");
        }
    }

    ~FileAppender() override {
        close();
        delete formatter;
    }

    void append(LogMessage message) override {
        lock_guard<mutex> lock(mtx);
        if (writer.is_open()) {
            formatter->format(message);
            writer << "\n";
            writer.flush(); // forces the data to be written immediately instead of waiting.
        }
    }

    void close() {
        lock_guard<mutex> lock(mtx);
        if (writer.is_open()) {
            writer.close();
        }
    }
};
