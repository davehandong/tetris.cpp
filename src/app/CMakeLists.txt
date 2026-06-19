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

add_executable(tetris WIN32 MACOSX_BUNDLE
    AudioPlayer.cpp
    main.cpp
    TetrisApp.cpp
)

set(TETRIS_ICON_ICO ${CMAKE_SOURCE_DIR}/assets/icons/tetris.ico)
set(TETRIS_ICON_ICNS ${CMAKE_SOURCE_DIR}/assets/icons/tetris.icns)
set(TETRIS_ICON_PNG ${CMAKE_SOURCE_DIR}/assets/icons/tetris.png)

if(WIN32)
    target_sources(tetris
        PRIVATE
            tetris.rc
    )
endif()

if(APPLE AND EXISTS ${TETRIS_ICON_ICNS})
    target_sources(tetris
        PRIVATE
            ${TETRIS_ICON_ICNS}
    )

    set_source_files_properties(${TETRIS_ICON_ICNS}
        PROPERTIES
            MACOSX_PACKAGE_LOCATION Resources
    )

    set_target_properties(tetris
        PROPERTIES
            MACOSX_BUNDLE_ICON_FILE tetris.icns
    )
endif()

if(MSVC)
    target_link_options(tetris
        PRIVATE
            /ENTRY:mainCRTStartup
    )
endif()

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

add_custom_command(TARGET tetris POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets/audio
        $<TARGET_FILE_DIR:tetris>/assets/audio
)

if(UNIX AND NOT APPLE)
    install(TARGETS tetris
        RUNTIME DESTINATION bin
    )

    install(DIRECTORY ${CMAKE_SOURCE_DIR}/assets/audio
        DESTINATION bin/assets
    )

    set(TETRIS_DESKTOP_ICON tetris)
    if(NOT EXISTS ${TETRIS_ICON_PNG} AND EXISTS ${TETRIS_ICON_ICO})
        set(TETRIS_DESKTOP_ICON ${CMAKE_INSTALL_PREFIX}/share/pixmaps/tetris.ico)
    endif()

    configure_file(
        ${CMAKE_SOURCE_DIR}/assets/linux/tetris.desktop.in
        ${CMAKE_CURRENT_BINARY_DIR}/tetris.desktop
        @ONLY
    )

    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/tetris.desktop
        DESTINATION share/applications
    )

    if(EXISTS ${TETRIS_ICON_PNG})
        install(FILES ${TETRIS_ICON_PNG}
            DESTINATION share/icons/hicolor/256x256/apps
            RENAME tetris.png
        )
    elseif(EXISTS ${TETRIS_ICON_ICO})
        install(FILES ${TETRIS_ICON_ICO}
            DESTINATION share/pixmaps
            RENAME tetris.ico
        )
    endif()
endif()
