add_executable(Shooter
    main.cpp
)

target_link_libraries(Shooter
    PRIVATE
        SDLGameEngine
)

# Copy engine shaders to output directory
copy_engine_shaders(Shooter)