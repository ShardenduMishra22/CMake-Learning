# 06 - Subdirectories

Learn how to organize large projects using subdirectories and `add_subdirectory()`.

## What You'll Learn

- Using `add_subdirectory()` for modular projects
- Parent and child CMakeLists.txt relationship
- Variable scope in subdirectories
- Organizing multi-component projects

## Project Structure

```
06-subdirectories/
├── README.md
├── CMakeLists.txt           # Root CMakeLists.txt
├── app/
│   ├── CMakeLists.txt       # App CMakeLists.txt
│   └── main.cpp
├── libs/
│   ├── math/
│   │   ├── CMakeLists.txt   # Math library CMakeLists.txt
│   │   ├── include/
│   │   │   └── math/
│   │   │       └── operations.h
│   │   └── src/
│   │       └── operations.cpp
│   └── utils/
│       ├── CMakeLists.txt   # Utils library CMakeLists.txt
│       ├── include/
│       │   └── utils/
│       │       └── string_helper.h
│       └── src/
│           └── string_helper.cpp
└── build/
```

## How add_subdirectory() Works

### Root CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.10)
project(MyProject)

# Process subdirectories
add_subdirectory(libs/math)
add_subdirectory(libs/utils)
add_subdirectory(app)
```

### Subdirectory CMakeLists.txt
```cmake
# libs/math/CMakeLists.txt
add_library(math STATIC src/operations.cpp)
target_include_directories(math PUBLIC include)
```

### Using Libraries
```cmake
# app/CMakeLists.txt
add_executable(myapp main.cpp)
target_link_libraries(myapp PRIVATE math utils)
```

## Variable Scope

### Parent to Child
```cmake
# Root CMakeLists.txt
set(MY_VAR "Hello")  # Available in all subdirectories

add_subdirectory(subdir)
```

### Child to Parent
```cmake
# subdir/CMakeLists.txt
set(CHILD_VAR "World" PARENT_SCOPE)  # Available in parent
```

### Example
```cmake
# Root
set(COMMON_FLAGS "-Wall -Wextra")
add_subdirectory(lib1)
add_subdirectory(lib2)

# lib1/CMakeLists.txt
# Can use ${COMMON_FLAGS}
```

## Benefits of Subdirectories

✅ **Modular Organization**
- Each component in its own directory
- Clear separation of concerns
- Independent CMakeLists.txt for each module

✅ **Reusability**
- Libraries can be easily reused
- Can be included in other projects
- Clear dependencies

✅ **Maintainability**
- Easier to navigate
- Parallel development
- Clear responsibility boundaries

## Common Patterns

### Pattern 1: Flat Library Structure
```
project/
├── CMakeLists.txt
├── lib1/
│   └── CMakeLists.txt
├── lib2/
│   └── CMakeLists.txt
└── app/
    └── CMakeLists.txt
```

### Pattern 2: Nested Libraries
```
project/
├── CMakeLists.txt
├── libs/
│   ├── CMakeLists.txt      # add_subdirectory() for each lib
│   ├── lib1/
│   │   └── CMakeLists.txt
│   └── lib2/
│       └── CMakeLists.txt
└── apps/
    └── app1/
        └── CMakeLists.txt
```

### Pattern 3: External Projects
```cmake
# Can add external directories
add_subdirectory(../external/library ${CMAKE_BINARY_DIR}/external)
```

## Target Visibility

Targets defined in subdirectories are visible in:
- Current directory
- Parent directories
- Other subdirectories (if processed after)

```cmake
# Root
add_subdirectory(lib1)
add_subdirectory(app)

# app/CMakeLists.txt can use lib1 target
target_link_libraries(myapp lib1)
```

## Binary Directory Structure

```
build/
├── CMakeFiles/
├── libs/
│   ├── math/
│   │   └── libmath.a
│   └── utils/
│       └── libutils.a
└── app/
    └── myapp
```

Each subdirectory gets its own build directory!

## Best Practices

### 1. One Target Per Directory
```
Good:
lib/math/CMakeLists.txt  → Creates 'math' target

Bad:
lib/CMakeLists.txt  → Creates 'math', 'utils', 'string' targets
```

### 2. Use Relative Paths
```cmake
# Good
add_subdirectory(libs/math)

# Avoid absolute paths
add_subdirectory(/home/user/project/libs/math)
```

### 3. Clear Dependencies
```cmake
# Make dependencies explicit
add_subdirectory(libs/math)    # Independent
add_subdirectory(libs/utils)   # Independent
add_subdirectory(app)          # Depends on math and utils
```

### 4. Export Include Directories
```cmake
# In library CMakeLists.txt
target_include_directories(mylib PUBLIC include)
# Users automatically get include paths!
```

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
./app/calculator
```

## Conditional Subdirectories

```cmake
option(BUILD_TESTS "Build test programs" ON)
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

option(BUILD_EXAMPLES "Build examples" OFF)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
```

## Common Issues

### Wrong Order
```cmake
# Wrong: app processed before lib
add_subdirectory(app)
add_subdirectory(lib)  # lib target not available in app!

# Correct: dependencies first
add_subdirectory(lib)
add_subdirectory(app)
```

### Missing PARENT_SCOPE
```cmake
# Child sets variable
set(MY_VAR "value")  # Not visible in parent!

# Correct
set(MY_VAR "value" PARENT_SCOPE)
```

## Exercise

1. Add a third library called `fileio`
2. Make it depend on `utils`
3. Update app to use all three libraries
4. Verify build order is correct

## Next Steps

Move to `07-finding-packages` to learn about using external libraries.
