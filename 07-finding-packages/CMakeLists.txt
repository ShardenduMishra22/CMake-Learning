cmake_minimum_required(VERSION 3.10)

project(FindPackageExample VERSION 1.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find the Threads package (standard, always available)
find_package(Threads REQUIRED)

# Check if found (always good practice)
if(Threads_FOUND)
    message(STATUS "Threads library found")
endif()

# Create executable
add_executable(thread_example src/main.cpp)

# Link against the imported Threads target
# Modern CMake uses imported targets like Threads::Threads
target_link_libraries(thread_example PRIVATE Threads::Threads)

# Example: Optional package
# Uncomment if you have CURL installed:
# find_package(CURL)
# if(CURL_FOUND)
#     message(STATUS "CURL found: ${CURL_VERSION}")
#     target_link_libraries(thread_example PRIVATE CURL::libcurl)
#     target_compile_definitions(thread_example PRIVATE HAS_CURL)
# else()
#     message(STATUS "CURL not found, some features disabled")
# endif()
