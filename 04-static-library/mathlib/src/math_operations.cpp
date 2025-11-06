#include <mathlib/math_operations.h>
#include <cmath>
#include <stdexcept>

namespace MathLib {
    double add(double a, double b) {
        return a + b;
    }

    double subtract(double a, double b) {
        return a - b;
    }

    double multiply(double a, double b) {
        return a * b;
    }

    double divide(double a, double b) {
        if (b == 0.0) {
            throw std::runtime_error("Division by zero");
        }
        return a / b;
    }

    double power(double base, double exponent) {
        return std::pow(base, exponent);
    }

    double sqrt(double x) {
        if (x < 0.0) {
            throw std::runtime_error("Square root of negative number");
        }
        return std::sqrt(x);
    }
}
