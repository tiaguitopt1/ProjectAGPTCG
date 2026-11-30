add_library(SDLGameEngine STATIC
    include/SDLGameEngine/Engine.h
    include/SDLGameEngine/Renderer.h
    include/SDLGameEngine/Texture.h
    include/SDLGameEngine/ResourceManager.h
    include/SDLGameEngine/ScrollingLayer.h

    src/Engine.cpp
    src/Platform/Platform.cpp
    src/Renderer/OpenGLRenderer.cpp
    src/Resources/Texture.cpp
    src/Resources/ResourceManager.cpp
    src/Graphics/ScrollingLayer.cpp
)

target_include_directories(SDLGameEngine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(SDLGameEngine
    PUBLIC
        SDL3::SDL3
        glad::glad
        OpenGL::GL
)

# Function to copy shaders to a target's output directory
function(copy_engine_shaders target)
    if(NOT TARGET ${target})
        return()
    endif()

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${target}>/shaders"

        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/engine/shaders"
            "$<TARGET_FILE_DIR:${target}>/shaders"

        COMMENT "Copying engine shaders to ${target} output directory"
        VERBATIM
    )
endfunction()

function(enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

enable_warnings(SDLGameEngine)