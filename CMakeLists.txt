cmake_minimum_required(VERSION 3.11)
project(Game flappy bird C)

set(CMAKE_C_STANDARD 11)


add_executable(untitled55
        main.c
        game.c
        pipes.c
        drawing.c
        drawing.h
        game.h
        game_types.h
        pipes.h
)

target_include_directories(Game flappy bird PRIVATE "${CMAKE_SOURCE_DIR}/raylib/include")
target_link_directories(Game flappy bird PRIVATE "${CMAKE_SOURCE_DIR}/raylib/lib")


target_link_libraries(Game flappy bird PRIVATE raylib opengl32 gdi32 winmm)