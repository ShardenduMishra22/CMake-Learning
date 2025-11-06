# Utils library
add_library(utils STATIC
    src/string_helper.cpp
)

target_include_directories(utils PUBLIC include)
