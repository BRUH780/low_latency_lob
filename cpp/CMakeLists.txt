# Minimum CMake version this file needs (you have CMake 4.3 bundled with Visual Studio).
cmake_minimum_required(VERSION 3.20)

# Project name and language (CXX = C++).
project(low_latency_lob LANGUAGES CXX)

# Use C++20, and fail instead of silently falling back to an older standard.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write compile_commands.json so editors (VS Code, clangd) understand the build.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# The program: one executable built from itch_parser.cpp. Add more .cpp files to this list as you create them.
add_executable(itch_parser
    src/main.cpp
    src/itch_modes.cpp
    src/parser.cpp
)

# Let your .cpp files #include headers from cpp/include/.
target_include_directories(itch_parser PRIVATE include)

# Turn on compiler warnings (catches bugs early).
if (MSVC)
    target_compile_options(itch_parser PRIVATE /W4 /permissive-)
else()
    target_compile_options(itch_parser PRIVATE -Wall -Wextra -Wpedantic)
endif()
