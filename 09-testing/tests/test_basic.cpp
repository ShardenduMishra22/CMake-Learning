#include "calculator.h"
#include <iostream>
#include <cmath>

#define ASSERT(condition, message) \
    if (!(condition)) { \
        std::cerr << "FAILED: " << message << std::endl; \
        return 1; \
    }

#define ASSERT_EQUAL(actual, expected, message) \
    if (std::abs((actual) - (expected)) > 0.0001) { \
        std::cerr << "FAILED: " << message << std::endl; \
        std::cerr << "  Expected: " << expected << std::endl; \
        std::cerr << "  Actual: " << actual << std::endl; \
        return 1; \
    }

int main() {
    Calculator calc;
    
    std::cout << "Running basic tests..." << std::endl;
    
#ifdef TEST_DIVISION_BY_ZERO
    // This test is expected to fail (throw exception)
    std::cout << "Testing division by zero..." << std::endl;
    calc.divide(10, 0);  // Should throw
    return 0;  // Should not reach here
#endif
    
    // Test addition
    std::cout << "  Testing addition..." << std::endl;
    ASSERT_EQUAL(calc.add(2, 3), 5, "2 + 3 should equal 5");
    ASSERT_EQUAL(calc.add(-1, 1), 0, "-1 + 1 should equal 0");
    ASSERT_EQUAL(calc.add(0, 0), 0, "0 + 0 should equal 0");
    
    // Test subtraction
    std::cout << "  Testing subtraction..." << std::endl;
    ASSERT_EQUAL(calc.subtract(5, 3), 2, "5 - 3 should equal 2");
    ASSERT_EQUAL(calc.subtract(0, 5), -5, "0 - 5 should equal -5");
    
    // Test multiplication
    std::cout << "  Testing multiplication..." << std::endl;
    ASSERT_EQUAL(calc.multiply(3, 4), 12, "3 * 4 should equal 12");
    ASSERT_EQUAL(calc.multiply(-2, 3), -6, "-2 * 3 should equal -6");
    ASSERT_EQUAL(calc.multiply(0, 100), 0, "0 * 100 should equal 0");
    
    // Test division
    std::cout << "  Testing division..." << std::endl;
    ASSERT_EQUAL(calc.divide(10, 2), 5, "10 / 2 should equal 5");
    ASSERT_EQUAL(calc.divide(7, 2), 3.5, "7 / 2 should equal 3.5");
    
    std::cout << "All basic tests passed!" << std::endl;
    return 0;
}
