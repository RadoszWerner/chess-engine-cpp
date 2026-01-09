cmake_minimum_required(VERSION 3.20)
project(Chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chess
    src/main.cpp
    src/Game.cpp
    src/Board.cpp
    src/pieces/Pawn.cpp
    src/pieces/Rook.cpp
    src/pieces/Bishop.cpp
    src/pieces/Knight.cpp
    src/pieces/Queen.cpp
    src/pieces/King.cpp
)
add_executable(run_tests
    src/tests.cpp
    src/Game.cpp
    src/Board.cpp
    src/pieces/Pawn.cpp
    src/pieces/Rook.cpp
    src/pieces/Bishop.cpp
    src/pieces/Knight.cpp
    src/pieces/Queen.cpp
    src/pieces/King.cpp
)