#ifndef LOGGER_H
#define LOGGER_H

#include <mutex>
#include <string>

class Logger {
private:
    std::mutex logMutex;
    std::string logFile;

public:
    explicit Logger(const std::string& filename);
    void log(const std::string& message);
};

#endif