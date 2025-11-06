#include <iostream>
#include <mathutils/mathutils.h>

int main() {
    std::cout << "Math Utils Application" << std::endl;
    std::cout << "======================" << std::endl;
    
    int a = 48, b = 18;
    
    std::cout << "\nGCD(" << a << ", " << b << ") = " 
              << MathUtils::gcd(a, b) << std::endl;
    std::cout << "LCM(" << a << ", " << b << ") = " 
              << MathUtils::lcm(a, b) << std::endl;
    
    std::cout << "\nFactorial(5) = " << MathUtils::factorial(5) << std::endl;
    std::cout << "Factorial(10) = " << MathUtils::factorial(10) << std::endl;
    
    std::cout << "\nIs 16 a perfect square? " 
              << (MathUtils::isPerfectSquare(16) ? "Yes" : "No") << std::endl;
    std::cout << "Is 20 a perfect square? " 
              << (MathUtils::isPerfectSquare(20) ? "Yes" : "No") << std::endl;
    
    return 0;
}
