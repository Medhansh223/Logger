# Logger System - Requirements

This document outlines the functional and non-functional requirements for the Low-Level Design (LLD) of the Logger System.

---

## 📋 Functional Requirements

1. **Multiple Log Levels (Extensible)**:
   - The system must support logging at different severity levels (e.g., `INFO`, `WARN`, `ERROR`).
   - It must be easily extensible to add new log levels later (e.g., `TRACE`, `DEBUG`, `FATAL`) with minimal code changes.

2. **Extensible Output Destinations (Appenders)**:
   - The logger must support delivering log messages to multiple destinations, including:
     - **Console Destination**: Writing logs to standard output.
     - **File Destination**: Appending logs to a local disk file.
   - The architecture must allow adding new output channels (e.g., database sinks, network sockets, messaging queues) in the future.

3. **Extensible Formatting Strategies (Formatters)**:
   - The system must support formatting log messages in different layouts, including:
     - **Plain Text layout** (standard formatted strings).
     - **JSON layout** (structured format).
   - Formatter strategies must be pluggable and extensible (e.g., to support XML or CSV in the future) without altering the appender destinations.

4. **Dynamic Handlers (Chain of Responsibility)**:
   - Handlers must be linkable in a chain, dynamically deciding which messages to handle or forward to successor links based on the severity level.

---

## ⚙️ Non-Functional Requirements

1. **Thread-Safety & High-Traffic Support**:
   - The logger must work correctly under heavy concurrent workloads with multiple threads logging at the same time.
   - Concurrent print outputs must be atomic. Output streams must not interleave or corrupt data (e.g., if Thread 1 writes `"World"` and Thread 2 writes `"Shubh"`, the output must display them as separate lines, not a garbled mix like `"Sworldhubh"`).

2. **Extensibility & Modularity**:
   - The system must adhere to the Open/Closed Principle: adding new appenders, formatters, or log levels must require zero modifications to the core dispatching class (`Logger`).

3. **Decoupled OOD Architecture**:
   - The logging mechanism, output location, formatting style, and severity level check must be fully decoupled and interface-driven.
