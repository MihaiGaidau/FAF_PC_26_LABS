cmake_minimum_required(VERSION 3.11)
project(untitled55 C)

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

target_include_directories(untitled55 PRIVATE "${CMAKE_SOURCE_DIR}/raylib/include")
target_link_directories(untitled55 PRIVATE "${CMAKE_SOURCE_DIR}/raylib/lib")
file(COPY "${CMAKE_SOURCE_DIR}/assets" DESTINATION "${CMAKE_BINARY_DIR}")

target_link_libraries(untitled55 PRIVATE raylib opengl32 gdi32 winmm)