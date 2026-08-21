# Logger System (C++ LLD Implementation)

A clean, modular, and header-only command-line implementation of a **Logger System** in C++.

This project showcases clean Low-Level Design (LLD) principles, object-oriented design patterns, and decoupled interfaces.

---

## 🚀 Features

- **Header-Only Architecture**: Fully inline header (`.h`) design (except for `main.cpp`) ensuring fast compilation and modular deployment.
- **Chain of Responsibility Routing**: Dynamically forward and filter logs through a chain of responsibility handlers (`Debug` -> `Info` -> `Warn` -> `Error` -> `Fatal`) based on the message severity level.
- **Decoupled Log Observers (Appenders)**: Register and trigger multiple handlers (`ConsoleAppender`, `FileAppender`) automatically when log messages match a target severity handler.
- **Pluggable Formatting Strategies**: Swap formatting strategies (`PlainTextFormatter`, `JsonFormatter`) on the fly for dispatched log messages.
- **Singleton Controller**: Global access to coordinate log requests through the singleton `Logger`.
- **Thread-Safety**: Synchronization mechanisms (`std::mutex`, `std::lock_guard`) protect the handlers and file appenders against concurrent thread collisions.

---

## 📂 Project Structure

```bash
├── main.cpp                     # Program entrypoint (orchestrates logging simulation)
├── Logger.h                     # Singleton controller providing global access to logging APIs
├── LogHandlerConfiguration.h   # Helper class to build the chain and subscribe level appenders
├── enums
│   └── LogLevel.h               # LogLevel enum class definition and string helper
├── model
│   └── LogMessage.h             # LogMessage class holding message, timestamp, and severity
├── formatter
│   ├── LogFormatter.h           # Abstract base class for log formatting strategies
│   ├── PlainTextFormatter.h     # Plain text layout formatter implementation
│   └── JsonFormatter.h          # JSON layout formatter implementation
├── appenders
│   ├── LogAppender.h            # LogAppender interface class (Observer)
│   ├── ConsoleAppender.h        # Outputs log messages to standard console output
│   └── FileAppender.h           # Appends logs to file synchronously using mutex locking
└── handlers
    ├── LogHandler.h             # Abstract base handler class holding chains and appender lists
    ├── DebugHandler.h           # Concrete handler filtering LogLevel::DEBUG
    ├── InfoHandler.h            # Concrete handler filtering LogLevel::INFO
    ├── WarnHandler.h            # Concrete handler filtering LogLevel::WARN
    ├── ErrorHandler.h           # Concrete handler filtering LogLevel::ERROR
    └── FatalHandler.h           # Concrete handler filtering LogLevel::FATAL
```

---

## 🛠️ Compilation & Execution

Compile the source code using any C++17 or C++20 compliant compiler:

```bash
# Compile the application
clang++ -std=c++20 main.cpp -o logger

# Run the logger application
./logger
```

---

## 📐 Design & Architecture

The system utilizes several software design patterns:

### 1. Chain of Responsibility Pattern
Routes log messages sequentially through severity level filters:
* **[`LogHandler`](file:///Users/medhansh/Desktop/logger/handlers/LogHandler.h)**: Abstract base class representing a handler containing `next` successor references.
* **[`DebugHandler`](file:///Users/medhansh/Desktop/logger/handlers/DebugHandler.h)**, **[`InfoHandler`](file:///Users/medhansh/Desktop/logger/handlers/InfoHandler.h)**, **[`WarnHandler`](file:///Users/medhansh/Desktop/logger/handlers/WarnHandler.h)**, **[`ErrorHandler`](file:///Users/medhansh/Desktop/logger/handlers/ErrorHandler.h)**, and **[`FatalHandler`](file:///Users/medhansh/Desktop/logger/handlers/FatalHandler.h)**: Concrete handler implementations implementing target `canHandle` checks.

### 2. Observer Pattern
Notifies registered observers (Appenders) when a matching handler processes a log:
* **[`LogAppender`](file:///Users/medhansh/Desktop/logger/appenders/LogAppender.h)**: Observer interface to receive updates.
* **[`ConsoleAppender`](file:///Users/medhansh/Desktop/logger/appenders/ConsoleAppender.h)**: Concrete observer printing to standard output.
* **[`FileAppender`](file:///Users/medhansh/Desktop/logger/appenders/FileAppender.h)**: Concrete observer appending synchronously to a target file.

### 3. Strategy Pattern
Enables decoupled and pluggable formatting algorithms:
* **[`LogFormatter`](file:///Users/medhansh/Desktop/logger/formatter/LogFormatter.h)**: Base layout formatting interface.
* **[`PlainTextFormatter`](file:///Users/medhansh/Desktop/logger/formatter/PlainTextFormatter.h)**: Concrete formatter strategy for standard text layout.
* **[`JsonFormatter`](file:///Users/medhansh/Desktop/logger/formatter/JsonFormatter.h)**: Concrete formatter strategy translating logs to JSON representation.

### 4. Singleton Pattern
Exposes a single global entry point for client log commands:
* **[`Logger`](file:///Users/medhansh/Desktop/logger/Logger.h)**: Thread-safe singleton controller directing messages into the active handler chain.
