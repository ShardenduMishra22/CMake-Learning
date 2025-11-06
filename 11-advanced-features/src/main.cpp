#include <iostream>
#include "utils.h"

int main() {
    std::cout << "Advanced CMake Features Example" << std::endl;
    std::cout << "===============================" << std::endl;
    std::cout << std::endl;
    
    Utils::printBuildInfo();
    
    std::cout << std::endl;
    std::cout << "This example demonstrates:" << std::endl;
    std::cout << "  - Generator expressions" << std::endl;
    std::cout << "  - Compiler detection" << std::endl;
    std::cout << "  - Platform detection" << std::endl;
    std::cout << "  - Build configuration" << std::endl;
    std::cout << "  - CMake options" << std::endl;
    
    return 0;
}
