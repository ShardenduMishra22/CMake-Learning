cmake_minimum_required(VERSION 3.10)

project(InstallExample VERSION 1.2.3)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use standard installation directories
include(GNUInstallDirs)

# Create a library
add_library(mathutils STATIC
    src/mathutils.cpp
)

target_include_directories(mathutils PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Create executable
add_executable(mathapp
    src/main.cpp
)

target_link_libraries(mathapp PRIVATE mathutils)

# ============== INSTALLATION ==============

# Install executable
install(TARGETS mathapp
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    COMPONENT runtime
)

# Install library
install(TARGETS mathutils
    EXPORT mathutilsTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    COMPONENT libraries
)

# Install headers
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
    COMPONENT development
)

# Install documentation
install(FILES README.md
    DESTINATION ${CMAKE_INSTALL_DOCDIR}
    COMPONENT documentation
)

# Export targets for use by other projects
install(EXPORT mathutilsTargets
    FILE mathutilsTargets.cmake
    NAMESPACE mathutils::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/mathutils
    COMPONENT development
)

# Create config file
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/mathutilsConfig.cmake.in
    ${CMAKE_BINARY_DIR}/mathutilsConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/mathutils
)

write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/mathutilsConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_BINARY_DIR}/mathutilsConfig.cmake
    ${CMAKE_BINARY_DIR}/mathutilsConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/mathutils
    COMPONENT development
)

# ============== PACKAGING ==============

set(CPACK_PACKAGE_NAME "MathUtils")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Mathematical Utilities Library")
set(CPACK_PACKAGE_VENDOR "Learning CMake")
set(CPACK_PACKAGE_CONTACT "student@example.com")
set(CPACK_RESOURCE_FILE_README "${CMAKE_SOURCE_DIR}/README.md")

# Component descriptions
set(CPACK_COMPONENT_RUNTIME_DISPLAY_NAME "Application")
set(CPACK_COMPONENT_RUNTIME_DESCRIPTION "Math application executable")

set(CPACK_COMPONENT_LIBRARIES_DISPLAY_NAME "Libraries")
set(CPACK_COMPONENT_LIBRARIES_DESCRIPTION "Static libraries")

set(CPACK_COMPONENT_DEVELOPMENT_DISPLAY_NAME "Development")
set(CPACK_COMPONENT_DEVELOPMENT_DESCRIPTION "Headers and CMake config files")

set(CPACK_COMPONENT_DOCUMENTATION_DISPLAY_NAME "Documentation")
set(CPACK_COMPONENT_DOCUMENTATION_DESCRIPTION "Documentation files")

# Choose generators based on platform
if(WIN32)
    set(CPACK_GENERATOR "ZIP;NSIS")
elseif(APPLE)
    set(CPACK_GENERATOR "TGZ;DragNDrop")
else()
    set(CPACK_GENERATOR "TGZ;DEB;RPM")
    
    # Debian-specific
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Learning CMake")
    set(CPACK_DEBIAN_PACKAGE_SECTION "devel")
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6, libstdc++6")
    
    # RPM-specific
    set(CPACK_RPM_PACKAGE_LICENSE "MIT")
    set(CPACK_RPM_PACKAGE_GROUP "Development/Libraries")
endif()

include(CPack)

# Print installation information
message(STATUS "")
message(STATUS "========== Installation Info ==========")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "Binary dir: ${CMAKE_INSTALL_BINDIR}")
message(STATUS "Library dir: ${CMAKE_INSTALL_LIBDIR}")
message(STATUS "Include dir: ${CMAKE_INSTALL_INCLUDEDIR}")
message(STATUS "=======================================")
message(STATUS "")
message(STATUS "To install: cmake --install .")
message(STATUS "To package: cpack")
message(STATUS "")
