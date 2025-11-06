#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Utils {
    std::string getPlatform();
    std::string getBuildType();
    std::string getLogLevel();
    void printBuildInfo();
}

#endif
