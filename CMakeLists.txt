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

target_link_libraries(untitled55 PRIVATE raylib opengl32 gdi32 winmm)

add_custom_command(TARGET untitled55 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:untitled55>/assets"
)