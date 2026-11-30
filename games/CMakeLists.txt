
# ---------------------------------------------------------------------------
# Games
# ---------------------------------------------------------------------------

# Copy the MSVC AddressSanitizer runtime beside each executable.
# This allows ASan builds to run from the terminal.
function(copy_msvc_asan_runtime target)
    if(MSVC AND ENGINE_ENABLE_ASAN)
        get_filename_component(
            MSVC_BIN_DIR
            "${CMAKE_CXX_COMPILER}"
            DIRECTORY
        )

        set(ASAN_RUNTIME_DLL
            "${MSVC_BIN_DIR}/clang_rt.asan_dynamic-x86_64.dll"
        )

        if(NOT EXISTS "${ASAN_RUNTIME_DLL}")
            message(FATAL_ERROR
                "MSVC AddressSanitizer runtime not found: ${ASAN_RUNTIME_DLL}"
            )
        endif()

        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${ASAN_RUNTIME_DLL}"
                "$<TARGET_FILE_DIR:${target}>"

            COMMENT "Copying AddressSanitizer runtime for ${target}"
            VERBATIM
        )
    endif()
endfunction()

add_subdirectory(Shooter)
add_subdirectory(Platformer)
