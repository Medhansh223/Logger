#include "Logger.h"
#include "appenders/ConsoleAppender.h"
#include "appenders/FileAppender.h"
#include "formatter/JsonFormatter.h"
#include "formatter/PlainTextFormatter.h"
#include "enums/LogLevel.h"

using namespace std;

int main() {
    Logger* logger = Logger::getInstance();

    logger->addAppenderForLevel(
        LogLevel::INFO,
        new ConsoleAppender(new PlainTextFormatter())
    );

    logger->addAppenderForLevel(
        LogLevel::ERROR,
        new ConsoleAppender(new JsonFormatter())
    );

    logger->addAppenderForLevel(
        LogLevel::ERROR,
        new FileAppender(new PlainTextFormatter(), "logs.txt")
    );

    // Usage
    logger->info("This is some key information"); // CONSOLE
    logger->error("Oh no! there's an error"); // CONSOLE + FILE

    return 0;
}
