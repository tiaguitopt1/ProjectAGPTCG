
add_executable(Platformer
    PlatformerGame.cpp
    PlatformerLevel.cpp
    PlatformerGame.h
    PlatformerLevel.h
)

target_link_libraries(Platformer
    PRIVATE
        SDLGameEngine
)

enable_warnings(Platformer)

# Copy engine shaders to the executable output directory.
copy_engine_shaders(Platformer)

# Copy Platformer assets if the directory exists.
set(PLATFORMER_ASSETS_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
)

if(EXISTS "${PLATFORMER_ASSETS_DIR}")
    add_custom_command(TARGET Platformer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:Platformer>/assets"

        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PLATFORMER_ASSETS_DIR}"
            "$<TARGET_FILE_DIR:Platformer>/assets"

        COMMENT "Copying Platformer assets to output directory"
        VERBATIM
    )
endif()

# Copy the ASan runtime when using MSVC with AddressSanitizer.
copy_msvc_asan_runtime(Platformer)

set_target_properties(Platformer PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:Platformer>"
    XCODE_SCHEME_WORKING_DIRECTORY "$<TARGET_FILE_DIR:Platformer>"
)
