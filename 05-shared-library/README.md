# 05 - Shared Library

Learn how to create and use shared (dynamic) libraries.

## What You'll Learn

- Creating shared libraries
- Symbol visibility and exports
- Runtime library loading
- When to use shared vs static libraries

## Project Structure

```
05-shared-library/
├── README.md
├── CMakeLists.txt
├── app/
│   └── main.cpp
└── logger/
    ├── include/
    │   └── logger/
    │       └── logger.h
    └── src/
        └── logger.cpp
```

## What is a Shared Library?

**Shared Library (.so on Linux, .dll on Windows, .dylib on macOS)**
- Separate file loaded at runtime
- Multiple programs can share the same library
- Smaller executables
- Can update library without recompiling programs
- Requires library file at runtime

## Static vs Shared Comparison

| Aspect | Static Library | Shared Library |
|--------|---------------|----------------|
| File Extension | .a (Linux), .lib (Win) | .so (Linux), .dll (Win) |
| Linking Time | Compile time | Runtime |
| Executable Size | Larger | Smaller |
| Memory Usage | Duplicated per app | Shared across apps |
| Deployment | Single file | Need library file |
| Updates | Recompile needed | Just replace library |
| Performance | Slightly faster | Slightly slower |

## Code Explanation

### Creating Shared Library

```cmake
add_library(logger SHARED
    logger/src/logger.cpp
)
```

### Symbol Visibility

On Windows, you need export/import declarations:

```cpp
#ifdef _WIN32
    #ifdef BUILDING_LOGGER
        #define LOGGER_API __declspec(dllexport)
    #else
        #define LOGGER_API __declspec(dllimport)
    #endif
#else
    #define LOGGER_API
#endif
```

Better approach using CMake's `GenerateExportHeader`:

```cmake
include(GenerateExportHeader)
generate_export_header(logger)
```

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .

# Run (need library in path)
./logger_app
```

## Runtime Library Path

### Linux
```bash
# Option 1: Add to LD_LIBRARY_PATH
export LD_LIBRARY_PATH=./build:$LD_LIBRARY_PATH
./logger_app

# Option 2: Use rpath (set in CMake)
cmake -DCMAKE_INSTALL_RPATH=./lib ..
```

### macOS
```bash
export DYLD_LIBRARY_PATH=./build:$DYLD_LIBRARY_PATH
```

### Windows
- Library must be in same directory as .exe
- Or in system PATH
- Or in a directory in PATH environment variable

## CMake RPATH Handling

```cmake
# Set RPATH for installed binaries
set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib")

# Use RPATH from build tree
set(CMAKE_BUILD_RPATH "${CMAKE_BINARY_DIR}")

# Add RPATH to installed binaries
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
```

## When to Use Shared Libraries

### ✅ Use Shared Libraries When:
- Multiple applications use the same code
- Library is large and updated frequently
- Want to save disk space
- Plugin architecture
- Need to update library without recompiling apps

### ✅ Use Static Libraries When:
- Simpler deployment (single executable)
- Better performance critical
- Library is small
- No need for independent updates

## Build Artifacts

```
build/
├── liblogger.so        # Shared library (Linux)
├── liblogger.dylib     # Shared library (macOS)
├── logger.dll          # Shared library (Windows)
└── logger_app          # Executable (needs library at runtime)
```

## Versioning Shared Libraries

```cmake
set_target_properties(logger PROPERTIES
    VERSION 1.2.3           # Library version
    SOVERSION 1            # API compatibility version
)
```

Results in:
```
liblogger.so       -> liblogger.so.1
liblogger.so.1     -> liblogger.so.1.2.3
liblogger.so.1.2.3 (actual file)
```

## Advanced: Plugin System

```cmake
add_library(plugin MODULE plugin.cpp)
```

MODULE libraries:
- Not linked, loaded at runtime with `dlopen()` (Linux) or `LoadLibrary()` (Windows)
- Used for plugins
- No need to link with `target_link_libraries()`

## Common Issues

### Library not found at runtime
```
error while loading shared libraries: liblogger.so: cannot open shared object file
```

**Solutions:**
1. Add library path to `LD_LIBRARY_PATH`
2. Install library to system location
3. Use RPATH in CMake
4. Copy library next to executable

### Undefined symbols
```
undefined reference to `Logger::log(std::string const&)`
```

**Solution:** Ensure you're linking the library:
```cmake
target_link_libraries(app PRIVATE logger)
```

## Exercise

1. Convert the mathlib from example 04 to a shared library
2. Set proper versioning (VERSION and SOVERSION)
3. Handle symbol exports properly
4. Test that it works at runtime

## Next Steps

Move to `06-subdirectories` to learn about organizing large projects.
