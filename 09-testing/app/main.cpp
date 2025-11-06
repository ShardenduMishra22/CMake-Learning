#include "calculator.h"
#include <iostream>

int main() {
    Calculator calc;
    
    std::cout << "Calculator Application" << std::endl;
    std::cout << "=====================" << std::endl;
    
    double a = 10.0, b = 5.0;
    
    std::cout << a << " + " << b << " = " << calc.add(a, b) << std::endl;
    std::cout << a << " - " << b << " = " << calc.subtract(a, b) << std::endl;
    std::cout << a << " * " << b << " = " << calc.multiply(a, b) << std::endl;
    std::cout << a << " / " << b << " = " << calc.divide(a, b) << std::endl;
    std::cout << a << " ^ 2 = " << calc.power(a, 2) << std::endl;
    std::cout << "sqrt(" << a << ") = " << calc.squareRoot(a) << std::endl;
    
    return 0;
}
