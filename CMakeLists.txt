cmake_minimum_required(VERSION 3.16)
project(lab5 LANGUAGES CXX)

add_executable(lab5 main.cpp noise.cpp terrain.cpp map_io.cpp)
set_target_properties(lab5 PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
if(MSVC)
    target_compile_options(lab5 PRIVATE /utf-8 /W4)
else()
    target_compile_options(lab5 PRIVATE -Wall -Wextra -Wpedantic)
endif()
