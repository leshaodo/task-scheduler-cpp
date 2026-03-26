# Multithreaded Task Scheduler (C++17)

A production-inspired task scheduler built in C++ demonstrating core distributed systems concepts.

## Features
- Thread pool with configurable worker threads
- Priority queue — high priority jobs preempt low priority ones
- Producer-consumer pattern using mutex and condition variables
- Thread-safe singleton logger with timestamped disk persistence
- Graceful shutdown with RAII cleanup

## Technologies
- C++17
- POSIX Threads (pthreads)
- Linux

## Build & Run
```bash
g++ -std=c++17 -pthread -I include src/ThreadPool.cpp src/Logger.cpp src/main.cpp -o task_scheduler
./task_scheduler
```

## Use Case
Simulates a disaster recovery task scheduler where high priority failover jobs preempt routine maintenance tasks — directly inspired by real-world BCDR systems.
