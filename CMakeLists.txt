cmake_minimum_required(VERSION 3.16)
project(ChessEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(OpenGL_GL_PREFERENCE GLVND)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_library(glad
    ${CMAKE_SOURCE_DIR}/include/glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
    ${CMAKE_SOURCE_DIR}/include/glad/include
)

add_executable(
    ChessEngine
    src/main.cpp
    src/Board/Board.cpp
    src/Board/Move.cpp
    src/Board/MoveState.cpp
    src/Enums/Enums.cpp
    src/Game/Game.cpp
    src/UI/ChessUI.cpp
    src/Engine/Engine.cpp
    src/Engine/Evaluation.cpp
)

target_compile_definitions(
    ChessEngine
    PRIVATE
    ASSET_ROOT="${CMAKE_SOURCE_DIR}"
)

target_include_directories(
    ChessEngine
    PRIVATE
    include
    glad/include
)

target_link_libraries(
    ChessEngine
    PRIVATE
    glad
    glfw
    OpenGL::OpenGL
)