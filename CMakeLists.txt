cmake_minimum_required(VERSION 4.3)
project(checkers LANGUAGES CXX)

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

# Reuse the font shipped with SFML's examples.
set(CHECKERS_FONT "${sfml_SOURCE_DIR}/examples/tennis/resources/tuffy.ttf")
configure_file("${CHECKERS_FONT}" "${CMAKE_CURRENT_BINARY_DIR}/tuffy.ttf" COPYONLY)
configure_file(board.png "${CMAKE_CURRENT_BINARY_DIR}/board.png" COPYONLY)

add_library(checkers_core
        Board.cpp
        BoardRendering.cpp
        Board.h
        Game.cpp
        Game.h
        Piece.cpp
        Piece.h
        Player.cpp
        Player.h
)

target_compile_features(checkers_core PUBLIC cxx_std_20)
set_target_properties(checkers_core PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(checkers_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(checkers_core PUBLIC SFML::Graphics)

if(MSVC)
    target_compile_options(checkers_core PRIVATE /W4)
else()
    target_compile_options(checkers_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(checkers main.cpp)
target_link_libraries(checkers PRIVATE checkers_core)

if(MSVC)
    target_compile_options(checkers PRIVATE /W4)
else()
    target_compile_options(checkers PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copy the board image next to the program so it can be loaded at runtime
add_custom_command(TARGET checkers POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/board.png" "$<TARGET_FILE_DIR:checkers>/board.png"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CHECKERS_FONT}" "$<TARGET_FILE_DIR:checkers>/tuffy.ttf"
        VERBATIM)

include(CTest)
if(BUILD_TESTING)
    add_executable(checkers_tests tests.cpp)
    target_link_libraries(checkers_tests PRIVATE checkers_core)
    add_test(NAME checkers_behavior COMMAND checkers_tests)
    set_tests_properties(checkers_behavior PROPERTIES
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
endif()
