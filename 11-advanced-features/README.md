# 11 - Advanced Features

Learn advanced CMake features and best practices.

## What You'll Learn

- Generator expressions
- Options and cache variables
- Compiler-specific settings
- Cross-compilation basics
- Modern CMake patterns
- Performance optimization

## Generator Expressions

Evaluated at build-system generation time:

### Common Expressions

```cmake
# Configuration-specific
$<CONFIG:Debug>                      # True if Debug build
$<$<CONFIG:Debug>:DEBUG_FLAG>        # DEBUG_FLAG only in Debug

# Compiler checks
$<CXX_COMPILER_ID:GNU>              # True if GCC
$<$<CXX_COMPILER_ID:MSVC>:/W4>      # /W4 only for MSVC

# Platform checks
$<PLATFORM_ID:Linux>
$<PLATFORM_ID:Windows>

# Target properties
$<TARGET_PROPERTY:mylib,INTERFACE_INCLUDE_DIRECTORIES>

# Build/Install interface
$<BUILD_INTERFACE:include>
$<INSTALL_INTERFACE:include/mylib>
```

### Practical Examples

```cmake
# Different flags per configuration
target_compile_options(myapp PRIVATE
    $<$<CONFIG:Debug>:-O0 -g>
    $<$<CONFIG:Release>:-O3 -DNDEBUG>
)

# Compiler-specific flags
target_compile_options(myapp PRIVATE
    $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:Clang>:-Weverything>
)

# Different paths for build vs install
target_include_directories(mylib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
```

## Options and Cache Variables

### Options

```cmake
option(BUILD_TESTS "Build test programs" ON)
option(ENABLE_LOGGING "Enable logging" OFF)
option(USE_STATIC_LIBS "Link statically" OFF)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
```

### Cache Variables

```cmake
set(MY_VAR "default" CACHE STRING "Description")
set(LOG_LEVEL "INFO" CACHE STRING "Logging level")
set_property(CACHE LOG_LEVEL PROPERTY STRINGS "DEBUG" "INFO" "WARNING" "ERROR")

# Advanced option
mark_as_advanced(ADVANCED_OPTION)
```

### Using Options

```bash
cmake -DBUILD_TESTS=OFF ..
cmake -DLOG_LEVEL=DEBUG ..
cmake -DCMAKE_BUILD_TYPE=Release ..
```

## Build Types

```cmake
# Set default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        "Debug" "Release" "MinSizeRel" "RelWithDebInfo"
    )
endif()

# Custom build type
set(CMAKE_CXX_FLAGS_CUSTOM "-O2 -g -DCUSTOM")
```

## Compiler and Linker Flags

### Modern Way (Target-based)

```cmake
target_compile_options(myapp PRIVATE
    -Wall -Wextra -Wpedantic
)

target_compile_definitions(myapp PRIVATE
    APP_VERSION="1.0"
    $<$<CONFIG:Debug>:DEBUG_MODE>
)

target_link_options(myapp PRIVATE
    -Wl,--as-needed
)
```

### Compiler Features

```cmake
target_compile_features(myapp PRIVATE
    cxx_std_17          # C++17
    cxx_lambda_init_captures
    cxx_auto_type
)

# Check feature availability
if(cxx_std_17 IN_LIST CMAKE_CXX_COMPILE_FEATURES)
    message(STATUS "C++17 supported")
endif()
```

## Detecting Compiler

```cmake
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    message(STATUS "Using GCC")
    target_compile_options(myapp PRIVATE -fno-rtti)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    message(STATUS "Using MSVC")
    target_compile_options(myapp PRIVATE /EHsc)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Using Clang")
    target_compile_options(myapp PRIVATE -stdlib=libc++)
endif()
```

## Platform Detection

```cmake
if(UNIX)
    if(APPLE)
        message(STATUS "Building for macOS")
    else()
        message(STATUS "Building for Linux")
    endif()
elseif(WIN32)
    message(STATUS "Building for Windows")
endif()

# Check architecture
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(STATUS "64-bit build")
else()
    message(STATUS "32-bit build")
endif()
```

## Functions and Macros

### Functions

```cmake
function(add_my_library name)
    add_library(${name} ${ARGN})
    target_compile_features(${name} PRIVATE cxx_std_11)
    target_compile_options(${name} PRIVATE -Wall)
endfunction()

add_my_library(mylib src1.cpp src2.cpp)
```

### Macros

```cmake
macro(set_default VAR DEFAULT)
    if(NOT DEFINED ${VAR})
        set(${VAR} ${DEFAULT})
    endif()
endmacro()

set_default(MY_VAR "default_value")
```

### Parsing Arguments

```cmake
function(my_install)
    cmake_parse_arguments(
        ARG                          # Prefix
        "OPTIONAL"                   # Options
        "DESTINATION"                # Single-value args
        "TARGETS;FILES"              # Multi-value args
        ${ARGN}
    )
    
    install(TARGETS ${ARG_TARGETS}
        DESTINATION ${ARG_DESTINATION}
    )
endfunction()

my_install(
    TARGETS myapp mylib
    DESTINATION bin
    OPTIONAL
)
```

## Include Guards

```cmake
# Modern (CMake 3.10+)
include_guard()

# Or check manually
if(DEFINED MY_CMAKE_INCLUDED)
    return()
endif()
set(MY_CMAKE_INCLUDED TRUE)
```

## File Operations

```cmake
# Read file
file(READ "${CMAKE_SOURCE_DIR}/version.txt" VERSION)

# Write file
file(WRITE "${CMAKE_BINARY_DIR}/output.txt" "Content")

# Append to file
file(APPEND "${CMAKE_BINARY_DIR}/log.txt" "Message\n")

# Copy file
file(COPY src/ DESTINATION dest/)

# Glob files (avoid for sources!)
file(GLOB_RECURSE HEADERS "include/*.h")

# Download file
file(DOWNLOAD
    https://example.com/file.txt
    ${CMAKE_BINARY_DIR}/file.txt
)
```

## String Operations

```cmake
string(TOUPPER "${MY_VAR}" MY_VAR_UPPER)
string(TOLOWER "${MY_VAR}" MY_VAR_LOWER)
string(REPLACE "old" "new" result "${input}")
string(REGEX MATCH "pattern" result "${input}")
string(STRIP "${input}" output)
```

## List Operations

```cmake
list(APPEND mylist item1 item2)
list(REMOVE_ITEM mylist item1)
list(LENGTH mylist len)
list(SORT mylist)
list(REVERSE mylist)
list(GET mylist 0 first_item)
```

## Message Types

```cmake
message(STATUS "Information")        # --  Message
message(WARNING "Warning message")   # CMake Warning
message(AUTHOR_WARNING "Dev warn")   # Author warning
message(SEND_ERROR "Error")          # Error, continues
message(FATAL_ERROR "Fatal")         # Error, stops
message(DEPRECATION "Deprecated")    # Deprecation warning
```

## Modern CMake Best Practices

### 1. Target-based, not directory-based

```cmake
# ✅ Good
target_include_directories(myapp PRIVATE include)
target_compile_definitions(myapp PRIVATE DEBUG=1)

# ❌ Bad
include_directories(include)
add_definitions(-DDEBUG=1)
```

### 2. Use PRIVATE/PUBLIC/INTERFACE

```cmake
target_link_libraries(mylib
    PUBLIC dependency1      # Needed by mylib and its users
    PRIVATE dependency2     # Only needed by mylib
    INTERFACE dependency3   # Only needed by users
)
```

### 3. Generator expressions over manual

```cmake
# ✅ Good
target_compile_definitions(myapp PRIVATE
    $<$<CONFIG:Debug>:DEBUG_MODE>
)

# ❌ Bad
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(myapp PRIVATE DEBUG_MODE)
endif()
```

### 4. Modern target names

```cmake
# ✅ Good
target_link_libraries(myapp PRIVATE Boost::filesystem)

# ❌ Bad  
target_link_libraries(myapp ${Boost_LIBRARIES})
include_directories(${Boost_INCLUDE_DIRS})
```

### 5. Don't modify global state

```cmake
# ❌ Bad
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

# ✅ Good
target_compile_options(myapp PRIVATE -Wall)
```

## Property System

```cmake
# Set target property
set_target_properties(myapp PROPERTIES
    CXX_STANDARD 17
    OUTPUT_NAME "my-app"
    VERSION 1.2.3
)

# Get target property
get_target_property(output_name myapp OUTPUT_NAME)

# Directory properties
set_directory_properties(PROPERTIES
    ADDITIONAL_CLEAN_FILES "extra.tmp"
)
```

## Cross-Compilation

```cmake
# Toolchain file (toolchain.cmake)
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)

set(CMAKE_FIND_ROOT_PATH /path/to/sysroot)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
```

```bash
cmake -DCMAKE_TOOLCHAIN_FILE=toolchain.cmake ..
```

## Exercise

1. Add option to enable/disable features
2. Use generator expressions for compiler flags
3. Create reusable function for common tasks
4. Add platform-specific code
5. Implement proper property inheritance

## Summary

You've learned:
- 11 comprehensive CMake topics
- From basic hello world to advanced features
- Modern CMake best practices
- Real-world project organization
- Testing, installation, and packaging

## Further Reading

- [CMake Documentation](https://cmake.org/documentation/)
- [Professional CMake](https://crascit.com/professional-cmake/)
- [More Modern CMake](https://github.com/toeb/moderncmake)
- [Awesome CMake](https://github.com/onqtam/awesome-cmake)
