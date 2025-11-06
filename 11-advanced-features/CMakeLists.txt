cmake_minimum_required(VERSION 3.10)

project(AdvancedFeatures VERSION 1.0.0 LANGUAGES CXX)

# ============== OPTIONS ==============

option(BUILD_EXAMPLES "Build example programs" ON)
option(ENABLE_WARNINGS "Enable compiler warnings" ON)
option(ENABLE_OPTIMIZATION "Enable optimizations" ON)

set(LOG_LEVEL "INFO" CACHE STRING "Logging level")
set_property(CACHE LOG_LEVEL PROPERTY STRINGS "DEBUG" "INFO" "WARNING" "ERROR")

# ============== BUILD TYPE ==============

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        "Debug" "Release" "RelWithDebInfo" "MinSizeRel"
    )
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Log level: ${LOG_LEVEL}")

# ============== COMPILER DETECTION ==============

message(STATUS "")
message(STATUS "Compiler Information:")
message(STATUS "  ID: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  Version: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  Path: ${CMAKE_CXX_COMPILER}")

# ============== LIBRARY ==============

add_library(advanced_lib STATIC
    src/utils.cpp
)

target_include_directories(advanced_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Set C++ standard using compile features
target_compile_features(advanced_lib PUBLIC cxx_std_11)

# Compiler-specific flags using generator expressions
if(ENABLE_WARNINGS)
    target_compile_options(advanced_lib PRIVATE
        $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic>
        $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra -Wpedantic>
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
    )
endif()

# Configuration-specific definitions
target_compile_definitions(advanced_lib PUBLIC
    LOG_LEVEL_${LOG_LEVEL}
    $<$<CONFIG:Debug>:DEBUG_BUILD>
    $<$<CONFIG:Release>:RELEASE_BUILD>
)

# ============== EXECUTABLE ==============

add_executable(advanced_app
    src/main.cpp
)

target_link_libraries(advanced_app PRIVATE advanced_lib)

# Optimization flags
if(ENABLE_OPTIMIZATION)
    target_compile_options(advanced_app PRIVATE
        $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:GNU>>:-O3 -march=native>
        $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:Clang>>:-O3 -march=native>
        $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/O2>
    )
endif()

# ============== FUNCTIONS ==============

function(print_target_info target)
    get_target_property(type ${target} TYPE)
    get_target_property(sources ${target} SOURCES)
    
    message(STATUS "")
    message(STATUS "Target: ${target}")
    message(STATUS "  Type: ${type}")
    message(STATUS "  Sources: ${sources}")
endfunction()

print_target_info(advanced_lib)
print_target_info(advanced_app)

# ============== PLATFORM INFO ==============

message(STATUS "")
message(STATUS "Platform Information:")
message(STATUS "  System: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Processor: ${CMAKE_SYSTEM_PROCESSOR}")

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(STATUS "  Architecture: 64-bit")
else()
    message(STATUS "  Architecture: 32-bit")
endif()

# ============== CUSTOM TARGET ==============

add_custom_target(info
    COMMAND ${CMAKE_COMMAND} -E echo "Project: ${PROJECT_NAME}"
    COMMAND ${CMAKE_COMMAND} -E echo "Version: ${PROJECT_VERSION}"
    COMMAND ${CMAKE_COMMAND} -E echo "Build type: ${CMAKE_BUILD_TYPE}"
    COMMAND ${CMAKE_COMMAND} -E echo "Compiler: ${CMAKE_CXX_COMPILER_ID}"
    COMMENT "Displaying project information"
)

message(STATUS "")
message(STATUS "To build: cmake --build .")
message(STATUS "To get info: cmake --build . --target info")
message(STATUS "")
