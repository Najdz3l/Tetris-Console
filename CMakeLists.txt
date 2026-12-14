cmake_minimum_required(VERSION 3.16)
project(tetris CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tetris
    src/main.cpp
    src/Game.cpp
    src/Renderer.cpp
    src/Terminal_linux.cpp
    src/Tetromino.cpp
    src/Board.cpp
)

if(MSVC)
    target_compile_options(tetris PRIVATE /W4 /utf-8)
else()
    target_compile_options(tetris PRIVATE -Wall -Wextra)
endif()
