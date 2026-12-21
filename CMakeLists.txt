cmake_minimum_required(VERSION 3.23)

project(Chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(Qt6_DIR "C:/Qt/6.12.1/mingw_64/lib/cmake/Qt6")

option(BUILD_QT_UI "Build Qt frontend" ON)
option(BUILD_OPENGL_UI "Build OpenGL frontend" OFF)

add_subdirectory(src/ChessEngine)

if(BUILD_QT_UI)
    add_subdirectory(src/UI_Qt)
endif()

if(BUILD_OPENGL_UI)
    add_subdirectory(src/UI)
endif()