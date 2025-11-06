#ifndef LOGGER_LOGGER_H
#define LOGGER_LOGGER_H

#include <string>
#include <iostream>
#include <fstream>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class Logger {
public:
    // Singleton pattern
    static Logger& getInstance();
    
    // Delete copy constructor and assignment
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    // Logging methods
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    
    // Configuration
    void setLevel(LogLevel level);
    void setOutputFile(const std::string& filename);
    
private:
    Logger();
    ~Logger();
    
    void log(LogLevel level, const std::string& message);
    std::string levelToString(LogLevel level);
    
    LogLevel currentLevel;
    std::ofstream outputFile;
    bool useFile;
};

#endif // LOGGER_LOGGER_H
