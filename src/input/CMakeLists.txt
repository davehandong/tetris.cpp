add_library(tetris_input_mapping
    InputMapper.cpp
)

target_include_directories(tetris_input_mapping
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(tetris_input
    RaylibInput.cpp
)

target_include_directories(tetris_input
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(tetris_input
    PUBLIC
        tetris_input_mapping
    PRIVATE
        raylib
)
