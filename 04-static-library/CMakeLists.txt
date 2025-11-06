cmake_minimum_required(VERSION 3.10)

project(MathLibrary VERSION 1.0)

# Create static library
add_library(mathlib STATIC
    mathlib/src/math_operations.cpp
)

# Set include directories for the library
# PUBLIC = consumers of mathlib also get these includes
target_include_directories(mathlib PUBLIC 
    mathlib/include
)

# Set C++ standard for the library
target_compile_features(mathlib PUBLIC cxx_std_11)

# Create executable
add_executable(calculator 
    app/main.cpp
)

# Link the library to the executable
# PRIVATE = only calculator needs mathlib, not consumers of calculator
target_link_libraries(calculator PRIVATE mathlib)
