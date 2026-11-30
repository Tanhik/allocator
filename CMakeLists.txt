cmake_minimum_required(VERSION 3.12)

project(allocator LANGUAGES CXX)

add_executable(allocator src/main.cpp)

set_target_properties(allocator PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(allocator PRIVATE /W4)
else()
    target_compile_options(allocator PRIVATE -Wall -Wextra -Wpedantic)
endif()
