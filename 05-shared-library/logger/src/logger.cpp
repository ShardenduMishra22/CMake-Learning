#include <logger/logger.h>
#include <ctime>
#include <iomanip>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() : currentLevel(LogLevel::INFO), useFile(false) {}

Logger::~Logger() {
    if (outputFile.is_open()) {
        outputFile.close();
    }
}

void Logger::setLevel(LogLevel level) {
    currentLevel = level;
}

void Logger::setOutputFile(const std::string& filename) {
    if (outputFile.is_open()) {
        outputFile.close();
    }
    outputFile.open(filename, std::ios::app);
    useFile = outputFile.is_open();
}

void Logger::debug(const std::string& message) {
    log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < currentLevel) {
        return;
    }
    
    // Get current time
    time_t now = time(nullptr);
    char timeStr[100];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localtime(&now));
    
    // Format log message
    std::string logMessage = std::string(timeStr) + " [" + levelToString(level) + "] " + message;
    
    // Output to console
    std::ostream& output = (level >= LogLevel::ERROR) ? std::cerr : std::cout;
    output << logMessage << std::endl;
    
    // Output to file if enabled
    if (useFile && outputFile.is_open()) {
        outputFile << logMessage << std::endl;
        outputFile.flush();
    }
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}
