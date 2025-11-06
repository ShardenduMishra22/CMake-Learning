#include <iostream>
#include <math/operations.h>
#include <utils/string_helper.h>

int main() {
    std::cout << "Multi-Module CMake Project Demo" << std::endl;
    std::cout << "================================" << std::endl;
    
    // Test math library
    std::cout << "\nMath Library:" << std::endl;
    std::cout << "Factorial of 5: " << Math::factorial(5) << std::endl;
    std::cout << "Fibonacci(10): " << Math::fibonacci(10) << std::endl;
    std::cout << "Is 17 prime? " << (Math::isPrime(17) ? "Yes" : "No") << std::endl;
    
    // Test utils library
    std::cout << "\nUtils Library:" << std::endl;
    std::string text = "  Hello, CMake!  ";
    std::cout << "Trimmed: '" << Utils::trim(text) << "'" << std::endl;
    
    std::string csv = "apple,banana,cherry";
    auto parts = Utils::split(csv, ',');
    std::cout << "Split: ";
    for (const auto& part : parts) {
        std::cout << part << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Joined: " << Utils::join(parts, " | ") << std::endl;
    
    return 0;
}
