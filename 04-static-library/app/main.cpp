#include <iostream>
#include <mathlib/math_operations.h>

int main() {
    std::cout << "Static Library Calculator" << std::endl;
    std::cout << "=========================" << std::endl;
    
    double a = 15.0, b = 4.0;
    
    std::cout << "a = " << a << ", b = " << b << std::endl;
    std::cout << "Addition: " << MathLib::add(a, b) << std::endl;
    std::cout << "Subtraction: " << MathLib::subtract(a, b) << std::endl;
    std::cout << "Multiplication: " << MathLib::multiply(a, b) << std::endl;
    std::cout << "Division: " << MathLib::divide(a, b) << std::endl;
    std::cout << "Power: " << MathLib::power(a, 2) << std::endl;
    std::cout << "Square root: " << MathLib::sqrt(a) << std::endl;
    
    return 0;
}
