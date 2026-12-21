add_library(ChessEngine STATIC
    Board/Board.cpp
    Board/Move.cpp
    Board/MoveState.cpp
    Enums/Enums.cpp
    Game/Game.cpp
    Engine/Engine.cpp
    Engine/Evaluation.cpp
)

target_compile_definitions(
    ChessEngine
    PUBLIC
)

target_include_directories(
    ChessEngine
    PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)