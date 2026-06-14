add_library(tetris_app_logic
    GameFlowController.cpp
    HorizontalMoveRepeater.cpp
)

target_include_directories(tetris_app_logic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(tetris_app_logic
    PUBLIC
        tetris_input_mapping
)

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
        tetris_app_logic
        tetris_config
        tetris_core
        tetris_input
        tetris_render
        raylib
)
