#include <iostream>
#include "math_functions.h"

int main() {
    std::cout << "Simple Calculator using CMake" << std::endl;
    std::cout << "================================" << std::endl;
    
    double a = 10.0, b = 5.0;
    
    std::cout << "a = " << a << ", b = " << b << std::endl;
    std::cout << "a + b = " << add(a, b) << std::endl;
    std::cout << "a - b = " << subtract(a, b) << std::endl;
    std::cout << "a * b = " << multiply(a, b) << std::endl;
    std::cout << "a / b = " << divide(a, b) << std::endl;
    
    return 0;
}
