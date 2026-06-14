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
