
cmake_minimum_required(VERSION 3.25)

# ---------------------------------------------------------------------------
# MSVC runtime library configuration
# ---------------------------------------------------------------------------

# Must be set before the first project() call.
cmake_policy(SET CMP0091 NEW)

# Debug: /MDd (Debug CRT)
# Release: /MD
set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
)

# ---------------------------------------------------------------------------
# Project
# ---------------------------------------------------------------------------

project(ProjectPTCG LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ---------------------------------------------------------------------------
# Warnings
# ---------------------------------------------------------------------------

function(enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()
endfunction()

# ---------------------------------------------------------------------------
# AddressSanitizer
# ---------------------------------------------------------------------------

option(ENGINE_ENABLE_ASAN "Build with AddressSanitizer" OFF)

if(ENGINE_ENABLE_ASAN)

    if(MSVC)

        string(
            REGEX REPLACE
            "/RTC[^ ]*"
            ""
            CMAKE_CXX_FLAGS_DEBUG
            "${CMAKE_CXX_FLAGS_DEBUG}"
        )

        add_compile_options(
            /fsanitize=address
            /Zi
        )

        add_link_options(/INCREMENTAL:NO)

    else()

        add_compile_options(
            -fsanitize=address
            -fno-omit-frame-pointer
        )

        add_link_options(-fsanitize=address)

    endif()

endif()

# ---------------------------------------------------------------------------
# MSVC AddressSanitizer runtime
# ---------------------------------------------------------------------------

# Copy the ASan runtime DLL beside each executable.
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

# ---------------------------------------------------------------------------
# Dependencies (vcpkg manifest mode)
# ---------------------------------------------------------------------------

find_package(SDL3 3.4 CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# ---------------------------------------------------------------------------
# Project targets
# ---------------------------------------------------------------------------

# Shared engine library.
add_subdirectory(SDLGameEngine)

# Two independent games using the same engine.
add_subdirectory(Shooter)
add_subdirectory(Platformer)