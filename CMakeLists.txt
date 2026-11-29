cmake_minimum_required(VERSION 3.25)

project(ProjectAPCG LANGUAGES C CXX)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Keep our target at the top of the IDE project tree
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ---------------------------------------------------------------------------
# Dependencies (from vcpkg manifest mode)
# ---------------------------------------------------------------------------
find_package(SDL3 3.4 CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

# ---------------------------------------------------------------------------
# Engine library (static)
# ---------------------------------------------------------------------------
add_subdirectory(engine)

# ---------------------------------------------------------------------------
# Game applications
# ---------------------------------------------------------------------------
add_subdirectory(games)

# ---------------------------------------------------------------------------
# Runtime configuration
# ---------------------------------------------------------------------------
set_target_properties(Shooter Platformer
    PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY   "${CMAKE_SOURCE_DIR}"
        XCODE_SCHEME_WORKING_DIRECTORY  "${CMAKE_SOURCE_DIR}"
)