# 07 - Finding Packages

Learn how to find and use external libraries with CMake's `find_package()`.

## What You'll Learn

- Using `find_package()` to locate libraries
- Config-mode vs Module-mode
- Linking to imported targets
- Common package configurations
- Setting up package search paths

## Project Structure

```
07-finding-packages/
├── README.md
├── CMakeLists.txt
└── src/
    └── main.cpp
```

## What is find_package()?

`find_package()` locates external libraries installed on your system and makes them available to your project.

### Two Modes

#### 1. Config Mode (Preferred)
```cmake
find_package(MyLib CONFIG REQUIRED)
```
- Looks for `MyLibConfig.cmake` or `mylib-config.cmake`
- Provided by the library itself
- Most modern libraries support this
- More reliable and accurate

#### 2. Module Mode
```cmake
find_package(MyLib MODULE REQUIRED)
```
- Looks for `FindMyLib.cmake`
- Provided by CMake or your project
- Fallback for older libraries

## Common Packages Example

### Using Threads
```cmake
find_package(Threads REQUIRED)
target_link_libraries(myapp PRIVATE Threads::Threads)
```

### Using Boost
```cmake
find_package(Boost 1.70 REQUIRED COMPONENTS filesystem system)
target_link_libraries(myapp PRIVATE Boost::filesystem Boost::system)
```

### Using OpenCV
```cmake
find_package(OpenCV REQUIRED)
target_link_libraries(myapp PRIVATE ${OpenCV_LIBS})
target_include_directories(myapp PRIVATE ${OpenCV_INCLUDE_DIRS})
```

## Modern CMake Imported Targets

Modern packages provide **imported targets**:

```cmake
find_package(CURL REQUIRED)
# ✅ Modern way (preferred)
target_link_libraries(myapp PRIVATE CURL::libcurl)

# ❌ Old way (avoid)
target_link_libraries(myapp PRIVATE ${CURL_LIBRARIES})
target_include_directories(myapp PRIVATE ${CURL_INCLUDE_DIRS})
```

**Benefits of imported targets:**
- Automatic include directories
- Automatic compile definitions
- Automatic dependencies
- Cleaner syntax

## Package Components

Some packages have multiple components:

```cmake
find_package(Qt5 REQUIRED COMPONENTS Core Widgets Gui)
target_link_libraries(myapp PRIVATE 
    Qt5::Core 
    Qt5::Widgets 
    Qt5::Gui
)
```

## Optional vs Required

```cmake
# Required (error if not found)
find_package(MyLib REQUIRED)

# Optional
find_package(MyLib)
if(MyLib_FOUND)
    target_link_libraries(myapp PRIVATE MyLib::MyLib)
    target_compile_definitions(myapp PRIVATE HAS_MYLIB)
endif()
```

## Package Search Paths

CMake searches in:
1. `CMAKE_PREFIX_PATH`
2. `<PackageName>_DIR`
3. System paths (`/usr/local`, `/usr`, etc.)
4. `CMAKE_MODULE_PATH` (for Find modules)

### Setting Search Paths

```cmake
# In CMakeLists.txt
set(CMAKE_PREFIX_PATH "/path/to/library" ${CMAKE_PREFIX_PATH})

# Or via command line
cmake -DCMAKE_PREFIX_PATH=/path/to/library ..

# For specific package
cmake -DMyLib_DIR=/path/to/MyLibConfig.cmake ..
```

## Version Requirements

```cmake
# Minimum version
find_package(MyLib 2.5 REQUIRED)

# Exact version
find_package(MyLib 2.5 EXACT REQUIRED)

# Version range (CMake 3.19+)
find_package(MyLib 2.5...<3.0 REQUIRED)
```

## Building Example

This example uses standard C++ threads (no external install needed):

```bash
mkdir build && cd build
cmake ..
cmake --build .
./thread_example
```

## Creating Find Modules

For libraries without CMake support, create `FindMyLib.cmake`:

```cmake
# FindMyLib.cmake
find_path(MYLIB_INCLUDE_DIR mylib.h
    PATHS /usr/local/include /usr/include
)

find_library(MYLIB_LIBRARY
    NAMES mylib
    PATHS /usr/local/lib /usr/lib
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(MyLib
    REQUIRED_VARS MYLIB_LIBRARY MYLIB_INCLUDE_DIR
)

if(MyLib_FOUND AND NOT TARGET MyLib::MyLib)
    add_library(MyLib::MyLib UNKNOWN IMPORTED)
    set_target_properties(MyLib::MyLib PROPERTIES
        IMPORTED_LOCATION "${MYLIB_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${MYLIB_INCLUDE_DIR}"
    )
endif()
```

Place in `cmake/` directory and add:
```cmake
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
find_package(MyLib REQUIRED)
```

## Package Variables

After `find_package(MyLib)`, available variables:
- `MyLib_FOUND` - Package was found
- `MyLib_VERSION` - Version string
- `MyLib_INCLUDE_DIRS` - Include directories
- `MyLib_LIBRARIES` - Libraries to link
- `MyLib_DEFINITIONS` - Compile definitions

**Modern packages** provide targets like `MyLib::MyLib` instead.

## Common Packages

### Standard Library
```cmake
find_package(Threads REQUIRED)
target_link_libraries(app Threads::Threads)
```

### JSON
```cmake
find_package(nlohmann_json REQUIRED)
target_link_libraries(app nlohmann_json::nlohmann_json)
```

### Testing
```cmake
find_package(GTest REQUIRED)
target_link_libraries(test_app GTest::GTest GTest::Main)
```

### Networking
```cmake
find_package(CURL REQUIRED)
target_link_libraries(app CURL::libcurl)
```

## Troubleshooting

### Package not found
```
CMake Error: Could not find a package configuration file provided by "MyLib"
```

**Solutions:**
1. Install the library
2. Set `CMAKE_PREFIX_PATH`
3. Set `MyLib_DIR` to config file location
4. Create a Find module

### Wrong version
```cmake
# Check version before using
if(MyLib_VERSION VERSION_LESS 2.0)
    message(FATAL_ERROR "MyLib 2.0+ required")
endif()
```

### Debug search
```cmake
set(CMAKE_FIND_DEBUG_MODE TRUE)
find_package(MyLib REQUIRED)
set(CMAKE_FIND_DEBUG_MODE FALSE)
```

## Exercise

1. Find and use a library installed on your system (e.g., CURL, zlib)
2. Make it optional with compile-time flag
3. Add version requirements
4. Test with and without the library

## Next Steps

Move to `08-custom-commands` to learn about custom build steps.
