#include "logger.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>

Logger::Logger(const std::string& filename)
    : logFile(filename) {
}

void Logger::log(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex);

    const auto now = std::chrono::system_clock::now();
    const std::time_t currentTime =
        std::chrono::system_clock::to_time_t(now);

    std::tm timeInfo{};

#ifdef _WIN32
    if (localtime_s(&timeInfo, &currentTime) != 0) {
#else
    if (localtime_r(&currentTime, &timeInfo) == nullptr) {
#endif
        std::cerr << "Unable to get current time.\n";
        return;
    }

    std::ostringstream timestamp;
    timestamp << std::put_time(&timeInfo, "%Y-%m-%d %H:%M:%S");

    std::ofstream file(logFile, std::ios::app);

    if (!file) {
        std::cerr << "Unable to open log file: " << logFile << '\n';
        return;
    }

    file << "[" << timestamp.str() << "] "
         << message << '\n';

    std::cout << "[" << timestamp.str() << "] "
              << message << '\n';
}