cmake_minimum_required(VERSION 3.10)

project(TestingExample VERSION 1.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable testing
enable_testing()

# Create a library to test
add_library(calculator STATIC
    src/calculator.cpp
)

target_include_directories(calculator PUBLIC src)

# Create main application
add_executable(calc_app app/main.cpp)
target_link_libraries(calc_app PRIVATE calculator)

# Test executables
add_executable(test_basic tests/test_basic.cpp)
target_link_libraries(test_basic PRIVATE calculator)

add_executable(test_advanced tests/test_advanced.cpp)
target_link_libraries(test_advanced PRIVATE calculator)

# Add tests
add_test(NAME BasicTests COMMAND test_basic)
add_test(NAME AdvancedTests COMMAND test_advanced)

# Set test properties
set_tests_properties(BasicTests PROPERTIES
    PASS_REGULAR_EXPRESSION "All basic tests passed"
    TIMEOUT 10
    LABELS "unit;basic"
)

set_tests_properties(AdvancedTests PROPERTIES
    PASS_REGULAR_EXPRESSION "All advanced tests passed"
    TIMEOUT 10
    LABELS "unit;advanced"
)

# Example of a test expected to fail
add_executable(test_division_by_zero tests/test_basic.cpp)
target_link_libraries(test_division_by_zero PRIVATE calculator)
target_compile_definitions(test_division_by_zero PRIVATE TEST_DIVISION_BY_ZERO)

add_test(NAME DivisionByZeroTest COMMAND test_division_by_zero)
set_tests_properties(DivisionByZeroTest PROPERTIES
    WILL_FAIL TRUE
    LABELS "edge-case"
)
