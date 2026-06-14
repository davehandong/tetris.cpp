add_library(tetris_core
    Board.cpp
    GameState.cpp
    PieceGenerator.cpp
    Tetromino.cpp
)

target_include_directories(tetris_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(tetris_core
    PUBLIC
        tetris_config
)
