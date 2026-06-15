add_library(tetris_render
    RaylibRenderer.cpp
    TetrominoPalette.cpp
)

target_include_directories(tetris_render
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(tetris_render
    PUBLIC
        tetris_app_logic
        tetris_core
    PRIVATE
        raylib
)
