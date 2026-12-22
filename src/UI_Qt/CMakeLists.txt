
set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64/lib/cmake/Qt6") #change this to the path of qt installation in your device

set(QT_QML_GENERATE_QMLLS_INI ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Concurrent)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(chess_ui
    main.cpp
)

set_source_files_properties(Theme.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)

file(GLOB CHESS_PIECES CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/chess_pieces/pieces/cburnett/*.svg"
)

qt_add_qml_module(chess_ui
    URI ChessUI
    VERSION 1.0
    QML_FILES 
        Main.qml 
        Theme.qml
        components/Board.qml
        components/Box.qml
        components/Button.qml
    RESOURCES
        ${CHESS_PIECES}
)

target_sources(chess_ui PRIVATE
    ${CMAKE_SOURCE_DIR}/include/Slime.h
)

target_link_libraries(chess_ui PRIVATE Qt6::Quick ChessEngine Qt6::Concurrent)