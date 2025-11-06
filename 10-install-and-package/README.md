# 10 - Install and Package

Learn how to install your project and create distributable packages.

## What You'll Learn

- Installing targets with `install()`
- Installation directories and paths
- Creating packages with CPack
- Exporting CMake configurations
- Making libraries findable

## Installation Basics

### Install Executable

```cmake
install(TARGETS myapp
    RUNTIME DESTINATION bin
)
```

### Install Library

```cmake
install(TARGETS mylib
    LIBRARY DESTINATION lib      # .so files
    ARCHIVE DESTINATION lib      # .a files
    RUNTIME DESTINATION bin      # .dll files (Windows)
)
```

### Install Headers

```cmake
install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)
```

### Install Files

```cmake
install(FILES README.md LICENSE
    DESTINATION share/doc/myproject
)
```

## Installation Paths

Standard locations:
- `bin/` - Executables
- `lib/` - Libraries
- `include/` - Headers
- `share/` - Data files, documentation
- `etc/` - Configuration files

### CMAKE_INSTALL_PREFIX

Default install location:
- Linux: `/usr/local`
- Windows: `C:/Program Files/${PROJECT_NAME}`

Change with:
```bash
cmake -DCMAKE_INSTALL_PREFIX=/opt/myapp ..
cmake --install .
```

## GNUInstallDirs

Use standard paths:

```cmake
include(GNUInstallDirs)

install(TARGETS myapp
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
```

## Installing

```bash
# Build
cmake --build .

# Install to CMAKE_INSTALL_PREFIX
cmake --install .

# Install to custom location
cmake --install . --prefix /opt/myapp

# Install specific component
cmake --install . --component runtime
```

## Installation Components

```cmake
install(TARGETS myapp
    RUNTIME DESTINATION bin
    COMPONENT runtime
)

install(TARGETS mylib
    LIBRARY DESTINATION lib
    COMPONENT libraries
)

install(DIRECTORY include/
    DESTINATION include
    COMPONENT development
)
```

Install separately:
```bash
cmake --install . --component runtime
cmake --install . --component development
```

## Export and Config Files

Make your library findable:

### 1. Export Targets

```cmake
install(TARGETS mylib
    EXPORT mylibTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
)

install(EXPORT mylibTargets
    FILE mylibTargets.cmake
    NAMESPACE mylib::
    DESTINATION lib/cmake/mylib
)
```

### 2. Create Config File

```cmake
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/mylibConfig.cmake.in
    ${CMAKE_BINARY_DIR}/mylibConfig.cmake
    INSTALL_DESTINATION lib/cmake/mylib
)

write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/mylibConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_BINARY_DIR}/mylibConfig.cmake
    ${CMAKE_BINARY_DIR}/mylibConfigVersion.cmake
    DESTINATION lib/cmake/mylib
)
```

### 3. Config Template

`cmake/mylibConfig.cmake.in`:
```cmake
@PACKAGE_INIT@

include("${CMAKE_CURRENT_LIST_DIR}/mylibTargets.cmake")

check_required_components(mylib)
```

### 4. Use in Other Projects

```cmake
find_package(mylib REQUIRED)
target_link_libraries(app mylib::mylib)
```

## CPack - Package Generation

### Basic CPack Setup

```cmake
include(CPack)

set(CPACK_PACKAGE_NAME "MyApp")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "My Application")
set(CPACK_PACKAGE_VENDOR "My Company")
set(CPACK_PACKAGE_CONTACT "email@example.com")

# Set generator
set(CPACK_GENERATOR "TGZ;ZIP")  # Tar.gz and Zip
```

### Platform-Specific Generators

```cmake
if(WIN32)
    set(CPACK_GENERATOR "NSIS;ZIP")  # Windows installer
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop;TGZ")  # macOS DMG
else()
    set(CPACK_GENERATOR "DEB;RPM;TGZ")  # Linux packages
endif()
```

### DEB Package (Debian/Ubuntu)

```cmake
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Your Name")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6, libstdc++6")
set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
```

### RPM Package (Fedora/RHEL)

```cmake
set(CPACK_RPM_PACKAGE_LICENSE "MIT")
set(CPACK_RPM_PACKAGE_GROUP "Applications/Engineering")
set(CPACK_RPM_PACKAGE_REQUIRES "glibc, libstdc++")
```

### Generate Package

```bash
cmake --build .
cpack

# Specific generator
cpack -G DEB
cpack -G RPM
cpack -G ZIP
```

## Complete Example

```cmake
cmake_minimum_required(VERSION 3.10)
project(MyApp VERSION 1.0.0)

include(GNUInstallDirs)

# Build library
add_library(mylib src/mylib.cpp)
target_include_directories(mylib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Build executable
add_executable(myapp src/main.cpp)
target_link_libraries(myapp mylib)

# Install targets
install(TARGETS myapp mylib
    EXPORT myappTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Install headers
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Install docs
install(FILES README.md LICENSE
    DESTINATION ${CMAKE_INSTALL_DOCDIR}
)

# Export targets
install(EXPORT myappTargets
    FILE myappTargets.cmake
    NAMESPACE myapp::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/myapp
)

# CPack
include(CPack)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_GENERATOR "TGZ;ZIP")
```

## Generator Expressions

For different build/install paths:

```cmake
target_include_directories(mylib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
```

## Install Scripts

Run custom install commands:

```cmake
install(CODE "
    message(STATUS \"Custom install step\")
    execute_process(COMMAND ${CMAKE_COMMAND} -E echo \"Installing...\")
")

install(SCRIPT ${CMAKE_SOURCE_DIR}/install_script.cmake)
```

## Exercise

1. Set up proper installation for all targets
2. Create a Config.cmake file for your library
3. Generate multiple package formats (TGZ, DEB, RPM)
4. Test finding your library in another project
5. Add installation components

## Next Steps

Move to `11-advanced-features` for advanced CMake concepts.
