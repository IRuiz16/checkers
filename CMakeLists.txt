cmake_minimum_required(VERSION 4.3)
project(checkers)

set(CMAKE_CXX_STANDARD 20)

# SFML (graphics library) is downloaded automatically the first time CMake runs
include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        SYSTEM)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SFML)

add_executable(checkers
        Color.h
        Board.cpp
        Board.h
        Game.cpp
        Game.h
        Piece.cpp
        Piece.h
        Player.cpp
        Player.h
        main.cpp
        main.h)

target_link_libraries(checkers PRIVATE SFML::Graphics)

# Copy the board image next to the program so it can be loaded at runtime
add_custom_command(TARGET checkers POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/board.png $<TARGET_FILE_DIR:checkers>/board.png)
