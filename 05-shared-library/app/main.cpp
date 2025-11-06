#include <iostream>
#include <logger/logger.h>

int main() {
    Logger& logger = Logger::getInstance();
    
    logger.setLevel(LogLevel::DEBUG);
    
    logger.debug("This is a debug message");
    logger.info("Application started");
    logger.warning("This is a warning");
    logger.error("This is an error message");
    
    logger.info("Changing log level to WARNING");
    logger.setLevel(LogLevel::WARNING);
    
    logger.debug("This debug won't be shown");
    logger.info("This info won't be shown");
    logger.warning("But this warning will be shown");
    logger.error("And this error too");
    
    return 0;
}
