cmake_minimum_required(VERSION 3.16)
project(tetris CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tetris
    src/main.cpp
    src/Game.cpp
    src/Renderer.cpp
    src/Tetromino.cpp
    src/Board.cpp
)

if(WIN32)
    target_sources(tetris PRIVATE src/Terminal_windows.cpp)
    # Wyłącza zbędne rzeczy w <windows.h>, w tym makra min i max, które psują std::max
    target_compile_definitions(tetris PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
else()
    target_sources(tetris PRIVATE src/Terminal_linux.cpp)
endif()

if(MSVC)
    target_compile_options(tetris PRIVATE /W4 /utf-8)
else()
    target_compile_options(tetris PRIVATE -Wall -Wextra)
endif()
