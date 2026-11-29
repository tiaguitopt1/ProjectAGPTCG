add_executable(Platformer
    main.cpp
)

target_link_libraries(Platformer
    PRIVATE
        SDLGameEngine
)

# Copy engine shaders to output directory
copy_engine_shaders(Platformer)