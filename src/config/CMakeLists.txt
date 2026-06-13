add_library(tetris_config INTERFACE)

target_include_directories(tetris_config
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
