cmake_minimum_required(VERSION 3.10)

project(CustomCommands VERSION 1.2.3)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure version header from template
configure_file(
    ${CMAKE_SOURCE_DIR}/templates/version.h.in
    ${CMAKE_BINARY_DIR}/version.h
    @ONLY
)

# Custom command to generate data file
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/generated_data.h
    COMMAND ${CMAKE_COMMAND} -E echo "// Auto-generated file" > ${CMAKE_BINARY_DIR}/generated_data.h
    COMMAND ${CMAKE_COMMAND} -E echo "const char* BUILD_TIME = __DATE__ \" \" __TIME__\;" >> ${CMAKE_BINARY_DIR}/generated_data.h
    COMMENT "Generating data header"
    VERBATIM
)

# If Python is available, use a script
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
    add_custom_command(
        OUTPUT ${CMAKE_BINARY_DIR}/python_generated.h
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/generate_data.py 
                ${CMAKE_BINARY_DIR}/python_generated.h
        DEPENDS ${CMAKE_SOURCE_DIR}/scripts/generate_data.py
        COMMENT "Running Python code generator"
        VERBATIM
    )
    set(EXTRA_SOURCES ${CMAKE_BINARY_DIR}/python_generated.h)
else()
    set(EXTRA_SOURCES "")
endif()

# Create executable with generated files
add_executable(custom_app 
    src/main.cpp
    ${CMAKE_BINARY_DIR}/generated_data.h
    ${EXTRA_SOURCES}
)

# Include build directory for generated headers
target_include_directories(custom_app PRIVATE ${CMAKE_BINARY_DIR})

# Post-build command
add_custom_command(
    TARGET custom_app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "Build completed successfully!"
    COMMENT "Post-build message"
)

# Custom target for generating a report (run manually)
add_custom_target(generate_report
    COMMAND ${CMAKE_COMMAND} -E echo "=== Build Report ===" > ${CMAKE_BINARY_DIR}/report.txt
    COMMAND ${CMAKE_COMMAND} -E echo "Project: ${PROJECT_NAME}" >> ${CMAKE_BINARY_DIR}/report.txt
    COMMAND ${CMAKE_COMMAND} -E echo "Version: ${PROJECT_VERSION}" >> ${CMAKE_BINARY_DIR}/report.txt
    COMMAND ${CMAKE_COMMAND} -E echo "Build directory: ${CMAKE_BINARY_DIR}" >> ${CMAKE_BINARY_DIR}/report.txt
    COMMAND ${CMAKE_COMMAND} -E echo "Report generated at ${CMAKE_BINARY_DIR}/report.txt"
    COMMENT "Generating build report"
    VERBATIM
)
