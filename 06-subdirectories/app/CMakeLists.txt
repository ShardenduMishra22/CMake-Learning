# Application executable
add_executable(calculator main.cpp)

# Link both libraries
# They're available because parent processed their subdirectories first
target_link_libraries(calculator PRIVATE math utils)
