cmake_minimum_required(VERSION 3.10)
project(ChessGame)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/Board.cpp
    src/Piece.cpp
    src/Game.cpp
    src/Move.cpp
)

# Header files
set(HEADERS
    include/Board.h
    include/Piece.h
    include/Game.h
)

# Create executable
add_executable(chess ${SOURCES} ${HEADERS})

# Compiler flags
target_compile_options(chess PRIVATE -Wall -Wextra -Wpedantic)

# Debug flags
set(CMAKE_BUILD_TYPE Debug)
target_compile_definitions(chess PRIVATE DEBUG)
