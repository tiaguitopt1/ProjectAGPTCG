cmake_minimum_required(VERSION 3.25)

project(ProjectAPCG LANGUAGES C CXX)


cmake_minimum_required(VERSION 3.25)

# Use the modern MSVC runtime library selection.
cmake_policy(SET CMP0091 NEW)

# Debug builds use the MSVC Debug CRT (/MDd).
set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
)

project(ProjectPTCG LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Keep our targets grouped in IDE project trees.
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
        # /RTC is incompatible with AddressSanitizer.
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
# Dependencies (from vcpkg manifest mode)
# ---------------------------------------------------------------------------
find_package(SDL3 3.4 CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

add_subdirectory(engine)
add_subdirectory(games)

