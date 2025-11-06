# CMake Learning Project

A comprehensive guide to learning CMake from basics to advanced concepts through practical examples.

## Table of Contents

1. [Introduction](#introduction)
2. [What is CMake?](#what-is-cmake)
3. [Installation](#installation)
4. [Project Structure](#project-structure)
5. [Learning Path](#learning-path)
6. [Quick Start](#quick-start)

## Introduction

This repository contains progressive examples to learn CMake build system. Each example builds upon the previous one, introducing new concepts and best practices.

## What is CMake?

CMake (Cross-platform Make) is an open-source, cross-platform family of tools designed to build, test, and package software. It uses compiler-independent configuration files to generate native makefiles and workspaces for various platforms.

### Why Use CMake?

- **Cross-platform**: Works on Windows, Linux, macOS, and more
- **Compiler-independent**: Supports GCC, Clang, MSVC, etc.
- **Modern build system**: Industry standard for C/C++ projects
- **Scalable**: From simple to complex projects
- **IDE integration**: Works with Visual Studio, CLion, VS Code, etc.

## Installation

### Linux (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install cmake g++
```

### Linux (Fedora)

```bash
sudo dnf install cmake gcc-c++
```

### macOS

```bash
brew install cmake
```

### Windows

Download from [cmake.org](https://cmake.org/download/) or use:

```powershell
choco install cmake
```

### Verify Installation

```bash
cmake --version
```

## Project Structure

```
CMake/
├── README.md                          # This file
├── 01-hello-world/                   # Basic CMake project
├── 02-multiple-files/                # Multiple source files
├── 03-headers-and-libraries/         # Using header files
├── 04-static-library/                # Creating static libraries
├── 05-shared-library/                # Creating shared/dynamic libraries
├── 06-subdirectories/                # Using subdirectories
├── 07-finding-packages/              # Finding and using external packages
├── 08-custom-commands/               # Custom build commands
├── 09-testing/                       # Adding tests with CTest
├── 10-install-and-package/           # Installation and packaging
└── 11-advanced-features/             # Advanced CMake features
```

## Learning Path

### Beginner Level

1. **Hello World** - Minimal CMake setup
2. **Multiple Files** - Compiling multiple source files
3. **Headers and Libraries** - Organizing code with headers

### Intermediate Level

4. **Static Library** - Creating and linking static libraries
5. **Shared Library** - Creating and linking shared libraries
6. **Subdirectories** - Multi-directory project organization
7. **Finding Packages** - Using external libraries

### Advanced Level

8. **Custom Commands** - Custom build steps
9. **Testing** - Unit testing with CTest
10. **Install and Package** - Installing and creating packages
11. **Advanced Features** - Generator expressions, toolchains, etc.

## Quick Start

### Build All Examples at Once

```bash
# Build all 11 examples with one command
./build-all.sh

# Show detailed build output
./build-all.sh --verbose

# Clean all build directories
./clean-all.sh
```

### Building Any Example

```bash
# Navigate to an example directory
cd 01-hello-world

# Create build directory
mkdir build
cd build

# Configure the project
cmake ..

# Build the project
cmake --build .

# Run the executable
./hello_world  # Linux/macOS
# or
.\Debug\hello_world.exe  # Windows
```

### Alternative: Using cmake presets (modern approach)

```bash
cd 01-hello-world
cmake --preset default
cmake --build --preset default
```

## CMake Basics

### Key Concepts

1. **CMakeLists.txt**: The configuration file that describes the project
2. **Build Directory**: Out-of-source builds keep source clean
3. **Targets**: Executables, libraries that CMake builds
4. **Variables**: Store and pass information
5. **Commands**: Functions that perform actions

### Common CMake Commands

```cmake
cmake_minimum_required(VERSION 3.10)  # Minimum CMake version
project(MyProject)                     # Project name
add_executable(app main.cpp)          # Create executable
add_library(mylib lib.cpp)            # Create library
target_link_libraries(app mylib)      # Link library to target
include_directories(include)           # Add include directories
```

## Best Practices

1. **Use modern CMake** (3.10+)
2. **Out-of-source builds** (never build in source directory)
3. **Use target-based commands** (`target_*` instead of global)
4. **Set C++ standard properly**
5. **Don't use `file(GLOB)`** for source files
6. **Use generator expressions** for conditional logic
7. **Separate interface from implementation**

## Resources

- [Official CMake Documentation](https://cmake.org/documentation/)
- [CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html)
- [Modern CMake](https://cliutils.gitlab.io/modern-cmake/)
- [Effective CMake](https://www.youtube.com/watch?v=bsXLMQ6WgIk)

## Contributing

Feel free to add more examples or improve existing ones!

## License

MIT License - Feel free to use for learning purposes.
