cmake_minimum_required(VERSION 3.16)

project(ChessEngine)

add_executable(
    ChessEngine
    src/main.cpp
    src/Board/Board.cpp
    src/Board/Move.cpp
    src/Board/MoveState.cpp
    src/Enums/Enums.cpp
    src/Game/Game.cpp
)

target_include_directories(
    ChessEngine
    PRIVATE
    include
)