#include "calculator.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

#define ASSERT_EQUAL(actual, expected, message) \
    if (std::abs((actual) - (expected)) > 0.0001) { \
        std::cerr << "FAILED: " << message << std::endl; \
        std::cerr << "  Expected: " << expected << std::endl; \
        std::cerr << "  Actual: " << actual << std::endl; \
        return 1; \
    }

#define ASSERT_THROWS(statement, message) \
    { \
        bool threw = false; \
        try { \
            statement; \
        } catch (...) { \
            threw = true; \
        } \
        if (!threw) { \
            std::cerr << "FAILED: " << message << " (expected exception)" << std::endl; \
            return 1; \
        } \
    }

int main() {
    Calculator calc;
    
    std::cout << "Running advanced tests..." << std::endl;
    
    // Test power
    std::cout << "  Testing power..." << std::endl;
    ASSERT_EQUAL(calc.power(2, 3), 8, "2^3 should equal 8");
    ASSERT_EQUAL(calc.power(5, 2), 25, "5^2 should equal 25");
    ASSERT_EQUAL(calc.power(10, 0), 1, "10^0 should equal 1");
    
    // Test square root
    std::cout << "  Testing square root..." << std::endl;
    ASSERT_EQUAL(calc.squareRoot(4), 2, "sqrt(4) should equal 2");
    ASSERT_EQUAL(calc.squareRoot(9), 3, "sqrt(9) should equal 3");
    ASSERT_EQUAL(calc.squareRoot(0), 0, "sqrt(0) should equal 0");
    
    // Test exception handling
    std::cout << "  Testing exception handling..." << std::endl;
    ASSERT_THROWS(calc.divide(1, 0), "Division by zero should throw");
    ASSERT_THROWS(calc.squareRoot(-1), "Square root of negative should throw");
    
    std::cout << "All advanced tests passed!" << std::endl;
    return 0;
}
