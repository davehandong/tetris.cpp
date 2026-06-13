add_executable(tetris
    main.cpp
    TetrisApp.cpp
)

target_include_directories(tetris
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(tetris
    PRIVATE
        tetris_config
        tetris_core
        tetris_input
        tetris_render
        raylib
)
