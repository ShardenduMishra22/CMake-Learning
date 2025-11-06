cmake_minimum_required(VERSION 3.10)

project(LoggerLibrary VERSION 1.0.0)

# Create shared library
add_library(logger SHARED
    logger/src/logger.cpp
)

# Set library properties
target_include_directories(logger PUBLIC 
    logger/include
)

target_compile_features(logger PUBLIC cxx_std_11)

# Set library version
set_target_properties(logger PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
)

# Platform-specific settings
if(WIN32)
    # Export all symbols on Windows
    set_target_properties(logger PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS ON
    )
endif()

# Create executable
add_executable(logger_app 
    app/main.cpp
)

# Link the shared library
target_link_libraries(logger_app PRIVATE logger)

# Set RPATH so the executable can find the library
if(UNIX AND NOT APPLE)
    set_target_properties(logger_app PROPERTIES
        BUILD_RPATH "${CMAKE_BINARY_DIR}"
        INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib"
    )
endif()
