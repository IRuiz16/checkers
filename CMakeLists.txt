cmake_minimum_required(VERSION 4.3)
project(checkers)

set(CMAKE_CXX_STANDARD 20)

add_executable(checkers main.cpp
        Board.cpp
        Board.h
        Game.cpp
        Game.h
        Piece.cpp
        Piece.h
        Player.cpp
        Player.h)
