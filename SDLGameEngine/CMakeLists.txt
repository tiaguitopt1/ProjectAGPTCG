add_library(SDLGameEngine STATIC
    # Public headers
    include/SDLGameEngine/Engine.h
    include/SDLGameEngine/Game.h
    include/SDLGameEngine/Level.h
    include/SDLGameEngine/Renderer.h
    include/SDLGameEngine/Texture.h
    include/SDLGameEngine/ResourceManager.h
    include/SDLGameEngine/ScrollingLayer.h
    include/SDLGameEngine/InputState.h
    include/SDLGameEngine/PhysicsWorld.h
    include/SDLGameEngine/SpriteAnimation.h

    # Engine implementation
    src/EntryPoint.cpp
    src/Engine.cpp
    src/Platform/Platform.cpp
    src/Renderer/OpenGLRenderer.cpp
    src/Resources/Texture.cpp
    src/Resources/ShaderProgram.cpp
    src/Resources/ShaderProgram.h
    src/Resources/ResourceManager.cpp
    src/Graphics/ScrollingLayer.cpp
    src/Graphics/SpriteAnimation.cpp
    src/Physics/PhysicsWorld.cpp

    # Input system
    src/Input/InputManager.h
    src/Input/InputManager.cpp
)

target_include_directories(SDLGameEngine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>

    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SDLGameEngine
    PRIVATE
        SDL3::SDL3
        box2d::box2d
        glad::glad
        glm::glm
)

# Copy the shaders to each executable's output directory.
function(copy_engine_shaders target)
    if(NOT TARGET ${target})
        return()
    endif()

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${target}>/shaders"

        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/shaders"
            "$<TARGET_FILE_DIR:${target}>/shaders"

        COMMENT "Copying engine shaders to ${target} output directory"
        VERBATIM
    )
endfunction()

enable_warnings(SDLGameEngine)
