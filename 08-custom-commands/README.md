# 08 - Custom Commands and Targets

Learn how to add custom build steps with `add_custom_command()` and `add_custom_target()`.

## What You'll Learn

- Running custom build commands
- Generating files during build
- Custom pre/post build steps
- Code generation
- File transformations

## Project Structure

```
08-custom-commands/
├── README.md
├── CMakeLists.txt
├── src/
│   └── main.cpp
├── templates/
│   └── version.h.in
└── scripts/
    └── generate_data.py
```

## add_custom_command()

Runs a command to generate output files:

```cmake
add_custom_command(
    OUTPUT generated_file.cpp
    COMMAND python ${CMAKE_SOURCE_DIR}/generate.py > generated_file.cpp
    DEPENDS ${CMAKE_SOURCE_DIR}/generate.py
    COMMENT "Generating source file"
)
```

### Three Forms

#### 1. Generate Output Files
```cmake
add_custom_command(
    OUTPUT file.txt
    COMMAND echo "Hello" > file.txt
    COMMENT "Creating file.txt"
)
```

#### 2. Pre-build Command
```cmake
add_custom_command(
    TARGET myapp PRE_BUILD
    COMMAND echo "Building myapp..."
)
```

#### 3. Post-build Command
```cmake
add_custom_command(
    TARGET myapp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy myapp myapp.backup
)
```

## add_custom_target()

Creates a target that always runs:

```cmake
add_custom_target(docs
    COMMAND doxygen Doxyfile
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Generating documentation"
)
```

Build with: `cmake --build . --target docs`

## Common Use Cases

### 1. Version Header Generation

```cmake
# Configure a header file with version info
configure_file(
    ${CMAKE_SOURCE_DIR}/version.h.in
    ${CMAKE_BINARY_DIR}/version.h
)
```

`version.h.in`:
```cpp
#define VERSION_MAJOR @PROJECT_VERSION_MAJOR@
#define VERSION_MINOR @PROJECT_VERSION_MINOR@
```

### 2. Code Generation

```cmake
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/generated.cpp
    COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/codegen.py
            -o ${CMAKE_BINARY_DIR}/generated.cpp
    DEPENDS ${CMAKE_SOURCE_DIR}/scripts/codegen.py
    COMMENT "Generating code"
)

add_executable(app main.cpp ${CMAKE_BINARY_DIR}/generated.cpp)
```

### 3. Resource Compilation

```cmake
add_custom_command(
    OUTPUT resources.c
    COMMAND xxd -i data.bin > resources.c
    DEPENDS data.bin
    COMMENT "Converting binary to C array"
)
```

### 4. Protocol Buffer Compilation

```cmake
find_package(Protobuf REQUIRED)

protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS message.proto)

add_executable(app main.cpp ${PROTO_SRCS} ${PROTO_HDRS})
target_link_libraries(app ${Protobuf_LIBRARIES})
```

### 5. Format/Lint Targets

```cmake
find_program(CLANG_FORMAT clang-format)

if(CLANG_FORMAT)
    file(GLOB_RECURSE ALL_SOURCE_FILES src/*.cpp src/*.h)
    
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${ALL_SOURCE_FILES}
        COMMENT "Formatting code with clang-format"
    )
endif()
```

## CMAKE_COMMAND

Cross-platform file operations:

```cmake
# Copy file
add_custom_command(
    TARGET app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy src dest
)

# Make directory
COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_DIR}

# Remove file
COMMAND ${CMAKE_COMMAND} -E remove file.txt

# Create symlink
COMMAND ${CMAKE_COMMAND} -E create_symlink src link
```

## Dependencies

### File Dependencies
```cmake
add_custom_command(
    OUTPUT output.txt
    COMMAND process input.txt > output.txt
    DEPENDS input.txt script.sh  # Rebuilds when these change
)
```

### Target Dependencies
```cmake
add_custom_target(run
    COMMAND ./myapp
    DEPENDS myapp  # Build myapp before running
)
```

## VERBATIM and USES_TERMINAL

```cmake
add_custom_command(
    OUTPUT file.txt
    COMMAND complex "command with spaces" --option="value"
    VERBATIM  # Properly escapes arguments
)

add_custom_target(interactive
    COMMAND python interactive_script.py
    USES_TERMINAL  # Shows output directly
)
```

## Building Example

```bash
mkdir build && cd build
cmake ..

# Build main executable (runs custom commands automatically)
cmake --build .

# Run custom target
cmake --build . --target generate_report

./custom_app
```

## Custom Target Examples

### Documentation
```cmake
add_custom_target(docs ALL
    COMMAND doxygen ${CMAKE_SOURCE_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
```

### Clean Extra Files
```cmake
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} --build . --target clean
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/generated
)
```

### Run Tests
```cmake
add_custom_target(run-tests
    COMMAND ctest --output-on-failure
    DEPENDS test_executable
)
```

## Best Practices

1. **Use COMMENT** - Explain what the command does
2. **List all DEPENDS** - Ensure rebuilds when inputs change
3. **Use VERBATIM** - Proper argument escaping
4. **Use CMAKE_COMMAND** - Cross-platform file operations
5. **Absolute paths** - Use `${CMAKE_SOURCE_DIR}` etc.

## Common Pitfalls

### Generated files not rebuilt
```cmake
# Wrong: file not added to any target
add_custom_command(OUTPUT gen.cpp COMMAND ...)

# Correct: add to executable
add_executable(app main.cpp gen.cpp)
```

### Command runs every time
```cmake
# Wrong: custom_target always runs
add_custom_target(gen COMMAND ...)

# Correct: custom_command with OUTPUT
add_custom_command(OUTPUT file.txt COMMAND ...)
```

## Exercise

1. Create a Python script that generates C++ code
2. Add custom command to run it during build
3. Use generated code in your application
4. Add a custom target for documentation
5. Add formatting target with clang-format

## Next Steps

Move to `09-testing` to learn about adding tests with CTest.
