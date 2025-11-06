# 01 - Hello World

The simplest possible CMake project - a single source file compiled into an executable.

## What You'll Learn

- Basic CMakeLists.txt structure
- Minimum required CMake version
- Project declaration
- Creating an executable
- Building and running

## Project Structure

```md
01-hello-world/
├── README.md
├── CMakeLists.txt
└── main.cpp
```

## Code Explanation

### CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.10)
```

- Specifies the minimum CMake version required
- Ensures compatibility and enables certain features

```cmake
project(HelloWorld)
```

- Declares the project name
- Optionally can specify version, description, languages

```cmake
add_executable(hello_world main.cpp)
```

- Creates an executable target named `hello_world`
- Links it with the source file `main.cpp`

## Building the Project

### Method 1: Manual Build Directory

```bash
# Create a build directory (out-of-source build)
mkdir build
cd build

# Configure the project (generate build files)
cmake ..

# Build the project
cmake --build .

# Run the executable
./hello_world
```

### Method 2: One-liner (CMake 3.13+)

```bash
cmake -B build && cmake --build build && ./build/hello_world
```

## What Happens During Build?

1. **Configuration Phase** (`cmake ..`)
   - Reads CMakeLists.txt
   - Detects compiler and platform
   - Generates native build files (Makefiles, Ninja files, etc.)
   - Creates CMakeCache.txt with configuration

2. **Build Phase** (`cmake --build .`)
   - Invokes the native build tool
   - Compiles source files
   - Links object files into executable
   - Places output in build directory

## Build Directory Contents

After building, you'll see:

```md
build/
├── CMakeCache.txt          # Configuration cache
├── CMakeFiles/             # Internal CMake files
├── cmake_install.cmake     # Installation rules
├── Makefile               # Generated build file (on Unix)
└── hello_world            # Your executable
```

## Key Concepts

### Out-of-Source Builds

- **Never** build in the source directory
- Keeps source tree clean
- Easy to delete and rebuild
- Can have multiple build configurations

### Generator

CMake uses a "generator" to create build files:

- **Unix Makefiles** (default on Linux/macOS)
- **Ninja** (faster, modern alternative)
- **Visual Studio** (on Windows)
- **Xcode** (on macOS)

Specify generator:

```bash
cmake -G Ninja ..
cmake -G "Visual Studio 16 2019" ..
```

## Common Issues

### CMake not found

```bash
# Check if CMake is installed
cmake --version

# Install if needed (Fedora)
sudo dnf install cmake
```

### Compiler not found

```bash
# Install build tools (Fedora)
sudo dnf install gcc-c++
```

### Wrong build directory

```bash
# If you accidentally built in source directory:
rm -rf CMakeCache.txt CMakeFiles/

# Always use a separate build directory
mkdir build && cd build
cmake ..
```

## Next Steps

Move to `02-multiple-files` to learn how to work with multiple source files.
