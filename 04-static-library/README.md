# 04 - Static Library

Learn how to create and link static libraries.

## What You'll Learn

- Creating static libraries with `add_library()`
- Linking libraries with `target_link_libraries()`
- Static vs Shared libraries
- Library organization best practices

## Project Structure

```
04-static-library/
├── README.md
├── CMakeLists.txt
├── app/
│   └── main.cpp
├── mathlib/
│   ├── include/
│   │   └── mathlib/
│   │       └── math_operations.h
│   └── src/
│       └── math_operations.cpp
└── build/
```

## What is a Static Library?

**Static Library (.a on Linux, .lib on Windows)**
- Archive of compiled object files
- Linked into executable at compile time
- Becomes part of the executable
- No runtime dependency on the library file
- Larger executable size

## Code Explanation

### Creating a Library

```cmake
add_library(mathlib STATIC
    mathlib/src/math_operations.cpp
)
```

**Library types:**
- `STATIC` - Static library (.a/.lib)
- `SHARED` - Shared library (.so/.dll)
- `MODULE` - Plugin library
- `INTERFACE` - Header-only library
- (empty) - BUILD_SHARED_LIBS determines type

### Linking Libraries

```cmake
target_link_libraries(calculator PRIVATE mathlib)
```

This tells CMake:
- `calculator` executable depends on `mathlib`
- Link `mathlib` into `calculator`
- Inherit include directories and compile options

### Modern CMake Pattern

```cmake
# 1. Create library
add_library(mathlib STATIC src/math.cpp)

# 2. Set library properties
target_include_directories(mathlib PUBLIC include)
target_compile_features(mathlib PUBLIC cxx_std_11)

# 3. Create executable
add_executable(app main.cpp)

# 4. Link library (inherits properties!)
target_link_libraries(app PRIVATE mathlib)
```

## Visibility Keywords

### In target_link_libraries

```cmake
target_link_libraries(myapp
    PRIVATE privatelib      # Only myapp uses it
    PUBLIC publiclib        # myapp and consumers use it
    INTERFACE interfacelib  # Only consumers use it
)
```

**Example:**
```cmake
# Library A uses Library B internally
target_link_libraries(libA PRIVATE libB)

# Library C exposes Library D in its API
target_link_libraries(libC PUBLIC libD)
```

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
./calculator
```

## Build Artifacts

After building:
```
build/
├── libmathlib.a           # Static library
└── calculator             # Executable (includes library code)
```

## Advantages of Static Libraries

✅ **Pros:**
- No runtime dependencies
- Faster function calls (no indirection)
- Easier deployment (single file)

❌ **Cons:**
- Larger executable size
- Code duplication (if multiple programs use it)
- Must recompile/relink to update library

## Library Organization Best Practices

### Namespace in Include Path

```
mathlib/
├── include/
│   └── mathlib/          # ← Namespace folder
│       └── math_ops.h
└── src/
    └── math_ops.cpp
```

Include as:
```cpp
#include <mathlib/math_ops.h>  // Clear origin
```

### Why Namespace Folders?

- Prevents header name conflicts
- Clear which library a header belongs to
- Professional project structure

## Common Patterns

### Header-Only Library
```cmake
add_library(headerlib INTERFACE)
target_include_directories(headerlib INTERFACE include)
```

### Object Library (Intermediate)
```cmake
add_library(objlib OBJECT src/file.cpp)
target_link_libraries(app1 objlib)
target_link_libraries(app2 objlib)
```

## Exercise

1. Add a new `statistics` library
2. Implement mean, median, mode functions
3. Link it to the calculator app
4. Use both libraries together

## Next Steps

Move to `05-shared-library` to learn about dynamic libraries.
