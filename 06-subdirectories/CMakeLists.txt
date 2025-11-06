cmake_minimum_required(VERSION 3.10)

project(MultiModuleProject VERSION 1.0)

# Set C++ standard for all targets
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add subdirectories in dependency order
# Libraries first, then applications that use them
add_subdirectory(libs/math)
add_subdirectory(libs/utils)
add_subdirectory(app)
