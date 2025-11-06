cmake_minimum_required(VERSION 3.10)

project(StringUtils VERSION 1.0)

# Create executable from sources
add_executable(string_app 
    src/main.cpp
    src/string_utils.cpp
)

# Add include directory (PRIVATE = only this target needs it)
target_include_directories(string_app PRIVATE include)

# Set C++ standard
target_compile_features(string_app PRIVATE cxx_std_11)
