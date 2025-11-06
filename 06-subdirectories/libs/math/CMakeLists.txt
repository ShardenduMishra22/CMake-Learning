# Math library
add_library(math STATIC
    src/operations.cpp
)

target_include_directories(math PUBLIC include)

# Can use parent's CMAKE_CXX_STANDARD
