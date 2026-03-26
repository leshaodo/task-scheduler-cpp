#include "Logger.h"
#include <iostream>
#include <chrono>
#include <ctime>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {
    logFile.open("logs/scheduler.log", std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Failed to open log file!\n";
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const std::string& message) {
    std::unique_lock<std::mutex> lock(logMutex);

    auto now = std::chrono::system_clock::now();
    std::time_t timeNow = std::chrono::system_clock::to_time_t(now);
    std::string timestamp = std::ctime(&timeNow);
    timestamp.pop_back();

    logFile << "[" << timestamp << "] " << message << "\n";
    logFile.flush();
    std::cout << "[" << timestamp << "] " << message << "\n";
}
