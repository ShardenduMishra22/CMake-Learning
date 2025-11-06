#include "utils.h"
#include <iostream>

namespace Utils {
    std::string getPlatform() {
#ifdef _WIN32
        return "Windows";
#elif __APPLE__
        return "macOS";
#elif __linux__
        return "Linux";
#else
        return "Unknown";
#endif
    }

    std::string getBuildType() {
#ifdef DEBUG_BUILD
        return "Debug";
#elif RELEASE_BUILD
        return "Release";
#else
        return "Unknown";
#endif
    }

    std::string getLogLevel() {
#ifdef LOG_LEVEL_DEBUG
        return "DEBUG";
#elif LOG_LEVEL_INFO
        return "INFO";
#elif LOG_LEVEL_WARNING
        return "WARNING";
#elif LOG_LEVEL_ERROR
        return "ERROR";
#else
        return "UNKNOWN";
#endif
    }

    void printBuildInfo() {
        std::cout << "Build Information:" << std::endl;
        std::cout << "  Platform: " << getPlatform() << std::endl;
        std::cout << "  Build Type: " << getBuildType() << std::endl;
        std::cout << "  Log Level: " << getLogLevel() << std::endl;
        
#ifdef __VERSION__
        std::cout << "  Compiler: " << __VERSION__ << std::endl;
#endif

        std::cout << "  Pointer Size: " << sizeof(void*) * 8 << "-bit" << std::endl;
    }
}
