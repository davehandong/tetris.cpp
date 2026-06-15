add_executable(tetris_input_mapping_tests
    input_mapping_tests.cpp
)

target_link_libraries(tetris_input_mapping_tests
    PRIVATE
        tetris_input_mapping
)

add_test(
    NAME tetris_input_mapping_tests
    COMMAND tetris_input_mapping_tests
)

add_executable(tetris_core_game_tests
    core_game_tests.cpp
)

target_link_libraries(tetris_core_game_tests
    PRIVATE
        tetris_core
)

add_test(
    NAME tetris_core_game_tests
    COMMAND tetris_core_game_tests
)

add_executable(tetris_horizontal_movement_tests
    horizontal_movement_tests.cpp
)

target_link_libraries(tetris_horizontal_movement_tests
    PRIVATE
        tetris_app_logic
        tetris_input_mapping
)

add_test(
    NAME tetris_horizontal_movement_tests
    COMMAND tetris_horizontal_movement_tests
)

add_executable(tetris_game_flow_tests
    game_flow_tests.cpp
)

target_link_libraries(tetris_game_flow_tests
    PRIVATE
        tetris_app_logic
        tetris_input_mapping
)

add_test(
    NAME tetris_game_flow_tests
    COMMAND tetris_game_flow_tests
)

add_executable(tetris_render_palette_tests
    render_palette_tests.cpp
)

target_link_libraries(tetris_render_palette_tests
    PRIVATE
        tetris_render
        tetris_core
        raylib
)

add_test(
    NAME tetris_render_palette_tests
    COMMAND tetris_render_palette_tests
)
