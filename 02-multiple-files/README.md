# 02 - Multiple Files

Learn how to compile a project with multiple source files.

## What You'll Learn

- Adding multiple source files to an executable
- Organizing code into separate files
- Function declarations and definitions
- Best practices for listing source files

## Project Structure

```md
02-multiple-files/
├── README.md
├── CMakeLists.txt
├── main.cpp
├── math_functions.cpp
└── math_functions.h
```

## Code Explanation

### CMakeLists.txt

```cmake
add_executable(calculator 
    main.cpp 
    math_functions.cpp
)
```

**Two approaches:**

1. **Explicit listing** (Recommended):

```cmake
add_executable(calculator 
    main.cpp
    math_functions.cpp
    another_file.cpp
)
```

2. **Using variables**:

```cmake
set(SOURCES
    main.cpp
    math_functions.cpp
)
add_executable(calculator ${SOURCES})
```

**⚠️ Avoid `file(GLOB)`:**

```cmake
# DON'T DO THIS (CMake won't detect new files automatically)
file(GLOB SOURCES "*.cpp")
add_executable(calculator ${SOURCES})
```

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
./calculator
```

## Key Concepts

### Compilation Process

1. **Preprocessing**: Handle #include, #define, etc.
2. **Compilation**: Convert .cpp to .o (object files)
3. **Linking**: Combine object files into executable

CMake handles all of this automatically!

### Header Files

- Headers (.h) declare interfaces
- Sources (.cpp) implement functionality
- CMake only needs .cpp files (headers are found automatically via #include)

### Why Not GLOB?

```cmake
file(GLOB SOURCES "*.cpp")  # ❌ Bad practice
```

**Problems:**

- CMake doesn't re-run when you add new files
- Need to manually re-run cmake
- Can include unwanted files
- Not reproducible across systems

**Solution:**

```cmake
set(SOURCES              # ✅ Good practice
    main.cpp
    math_functions.cpp
)
```

## Organizing Multiple Files

### Small Projects

```cmake
add_executable(app
    main.cpp
    file1.cpp
    file2.cpp
    file3.cpp
)
```

### Medium Projects

```cmake
set(SOURCES
    main.cpp
    src/file1.cpp
    src/file2.cpp
    src/file3.cpp
)
add_executable(app ${SOURCES})
```

### Large Projects

Use subdirectories and libraries (covered in later examples).

## Exercise

Try adding more functions:

1. Add `power.cpp` and `power.h` with a power function
2. Add it to CMakeLists.txt
3. Use it in main.cpp
4. Rebuild

## Next Steps

Move to `03-headers-and-libraries` to learn about proper header organization.

---

If you don’t list all sources explicitly in `add_executable`, CMake won’t know which files to compile.

Example:

```cmake
add_executable(calculator main.cpp)
```

If `main.cpp` includes `math_functions.h` but you don’t list `math_functions.cpp`, it won’t be compiled or linked automatically. Result: **undefined reference** linker errors for functions defined in `math_functions.cpp`.

CMake does not auto-detect `.cpp` files. You must either:

1. **List them manually**, or
2. Use a file glob (not recommended for large projects):

   ```cmake
   file(GLOB SRC_FILES *.cpp)
   add_executable(calculator ${SRC_FILES})
   ```

Explicit listing is preferred because it ensures reproducible, predictable builds.

---
