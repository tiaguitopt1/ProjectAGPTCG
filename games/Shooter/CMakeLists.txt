
add_executable(Shooter
    main.cpp
)

target_link_libraries(Shooter
    PRIVATE
        SDLGameEngine
)

# Copy engine shaders to the executable output directory.
copy_engine_shaders(Shooter)


# ------------------------------------------------------------
# Copy Shooter assets
# ------------------------------------------------------------

set(SHOOTER_ASSETS_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
)

if(NOT EXISTS "${SHOOTER_ASSETS_DIR}/galaxy2.bmp")
    message(FATAL_ERROR
        "Shooter background not found: ${SHOOTER_ASSETS_DIR}/galaxy2.bmp"
    )
endif()

add_custom_command(TARGET Shooter POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:Shooter>/assets"

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${SHOOTER_ASSETS_DIR}"
        "$<TARGET_FILE_DIR:Shooter>/assets"

    COMMENT "Copying Shooter assets to output directory"

    VERBATIM
)
