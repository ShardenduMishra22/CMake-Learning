#ifndef UTILS_STRING_HELPER_H
#define UTILS_STRING_HELPER_H

#include <string>
#include <vector>

namespace Utils {
    std::string trim(const std::string& str);
    std::vector<std::string> split(const std::string& str, char delimiter);
    std::string join(const std::vector<std::string>& vec, const std::string& delimiter);
}

#endif
