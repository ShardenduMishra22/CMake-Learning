# 09 - Testing with CTest

Learn how to add and run tests using CMake's built-in CTest framework.

## What You'll Learn

- Enabling testing with `enable_testing()`
- Adding tests with `add_test()`
- Running tests with `ctest`
- Test properties and fixtures
- Integration with testing frameworks

## Project Structure

```
09-testing/
├── README.md
├── CMakeLists.txt
├── src/
│   ├── calculator.h
│   └── calculator.cpp
├── tests/
│   ├── test_basic.cpp
│   └── test_advanced.cpp
└── app/
    └── main.cpp
```

## Enabling Tests

```cmake
enable_testing()
```

Add this to your root CMakeLists.txt to enable testing.

## Adding Simple Tests

```cmake
# Executable test
add_test(NAME mytest COMMAND test_executable)

# Executable with arguments
add_test(NAME argtest COMMAND test_executable --flag value)

# Script test
add_test(NAME script COMMAND python test.py)
```

## Running Tests

```bash
# Build and run all tests
cmake --build .
ctest

# Verbose output
ctest -V
ctest --output-on-failure

# Run specific test
ctest -R test_name

# Run tests in parallel
ctest -j4
```

## Test Properties

```cmake
add_test(NAME mytest COMMAND test_app)

set_tests_properties(mytest PROPERTIES
    PASS_REGULAR_EXPRESSION "Success"
    FAIL_REGULAR_EXPRESSION "Error"
    TIMEOUT 30
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
```

### Common Properties

- `PASS_REGULAR_EXPRESSION` - Must match for test to pass
- `FAIL_REGULAR_EXPRESSION` - Test fails if matches
- `TIMEOUT` - Kill test after N seconds
- `WILL_FAIL` - Test is expected to fail
- `DEPENDS` - Run after other tests
- `LABELS` - Group tests by label
- `COST` - Higher cost tests run first

## Test Fixtures

```cmake
# Setup fixture
add_test(NAME setup_db COMMAND setup_database)
set_tests_properties(setup_db PROPERTIES FIXTURES_SETUP Database)

# Tests requiring fixture
add_test(NAME test1 COMMAND test1)
set_tests_properties(test1 PROPERTIES FIXTURES_REQUIRED Database)

# Cleanup fixture
add_test(NAME cleanup_db COMMAND cleanup_database)
set_tests_properties(cleanup_db PROPERTIES FIXTURES_CLEANUP Database)
```

## Using Google Test

```cmake
find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(test_app test.cpp)
target_link_libraries(test_app GTest::GTest GTest::Main)

# Auto-discover tests
gtest_discover_tests(test_app)
```

## Using Catch2

```cmake
find_package(Catch2 REQUIRED)

add_executable(test_app test.cpp)
target_link_libraries(test_app Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(test_app)
```

## Simple Testing Without Framework

```cpp
// test_basic.cpp
#include "calculator.h"
#include <iostream>

int main() {
    Calculator calc;
    
    // Test addition
    if (calc.add(2, 3) != 5) {
        std::cerr << "Addition test failed!" << std::endl;
        return 1;  // Non-zero = failure
    }
    
    std::cout << "All tests passed!" << std::endl;
    return 0;  // Zero = success
}
```

## Building and Running

```bash
mkdir build && cd build
cmake ..
cmake --build .

# Run all tests
ctest

# Verbose output
ctest -V

# Only run tests matching pattern
ctest -R basic

# Show only failures
ctest --output-on-failure

# Parallel execution
ctest -j8
```

## CTest Output

```
Test project /path/to/build
    Start 1: test_basic
1/3 Test #1: test_basic .......................   Passed    0.01 sec
    Start 2: test_advanced
2/3 Test #2: test_advanced ....................   Passed    0.02 sec
    Start 3: test_integration
3/3 Test #3: test_integration .................   Passed    0.05 sec

100% tests passed, 0 tests failed out of 3
```

## Advanced CTest Features

### Labels
```cmake
set_tests_properties(test1 test2 PROPERTIES LABELS "unit")
set_tests_properties(test3 PROPERTIES LABELS "integration")

# Run only unit tests
# ctest -L unit
```

### Cost-based Scheduling
```cmake
set_tests_properties(slow_test PROPERTIES COST 100)
set_tests_properties(fast_test PROPERTIES COST 1)
# Higher cost tests run first in parallel mode
```

### Test Dependencies
```cmake
add_test(NAME test_init COMMAND init)
add_test(NAME test_main COMMAND main)
set_tests_properties(test_main PROPERTIES DEPENDS test_init)
```

## Environment Variables

```cmake
set_tests_properties(mytest PROPERTIES
    ENVIRONMENT "VAR1=value1;VAR2=value2"
)
```

## Memcheck with Valgrind

```bash
ctest -T memcheck
ctest -T memcheck --output-on-failure
```

## Coverage

```cmake
option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

if(ENABLE_COVERAGE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif()
```

```bash
cmake -DENABLE_COVERAGE=ON ..
cmake --build .
ctest
gcovr -r ..
```

## Testing Best Practices

1. **Separate test executables** - One per test suite
2. **Use fixtures** - Setup/teardown properly
3. **Fast tests** - Keep unit tests quick
4. **Isolated tests** - No dependencies between tests
5. **Descriptive names** - Clear what each test does
6. **Regular expressions** - Validate output
7. **Timeout protection** - Prevent hanging tests

## Common Patterns

### Function for Adding Tests
```cmake
function(add_unit_test test_name)
    add_executable(${test_name} tests/${test_name}.cpp)
    target_link_libraries(${test_name} PRIVATE mylib)
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction()

add_unit_test(test_basic)
add_unit_test(test_advanced)
```

### Dashboard Submission
```cmake
include(CTest)  # Instead of enable_testing()

# Enables dashboard submission
# ctest -D Experimental
```

## Exercise

1. Add more test cases for different operations
2. Add a test that is expected to fail (division by zero)
3. Use test fixtures for setup/teardown
4. Add labels to categorize tests
5. Set appropriate timeouts

## Next Steps

Move to `10-install-and-package` to learn about installation and packaging.
