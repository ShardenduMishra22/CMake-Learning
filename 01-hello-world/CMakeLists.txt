# Minimum CMake version required to build this project
cmake_minimum_required(VERSION 3.10)

# Project name and version
project(HelloWorld VERSION 1.0)

# Create an executable named 'hello_world' from main.cpp
add_executable(hello_world main.cpp)

# Set C++ standard (optional but recommended)
set_property(TARGET hello_world PROPERTY CXX_STANDARD 11)
set_property(TARGET hello_world PROPERTY CXX_STANDARD_REQUIRED ON)
