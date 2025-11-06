cmake_minimum_required(VERSION 3.10)

project(Calculator VERSION 1.0)

# List all source files explicitly (best practice)
add_executable(
    calculator 
    main.cpp 
    power.cpp
    math_functions.cpp
)

# Set C++ standard
set_property(TARGET calculator PROPERTY CXX_STANDARD 11)
set_property(TARGET calculator PROPERTY CXX_STANDARD_REQUIRED ON)
