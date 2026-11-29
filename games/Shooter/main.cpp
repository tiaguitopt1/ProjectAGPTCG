
#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Texture.h"

#include <iostream>

int main()
{
    SDLGameEngine::Engine engine;


    // --------------------------------------------------------
    // Configure the game window
    // --------------------------------------------------------

    SDLGameEngine::EngineConfig config;

    config.title = "Shooter - Xenon 2000";

    config.width = 800;
    config.height = 600;

    config.bgColor[0] = 0.05f;
    config.bgColor[1] = 0.05f;
    config.bgColor[2] = 0.1f;
    config.bgColor[3] = 1.0f;


    // --------------------------------------------------------
    // Initialize the engine
    // --------------------------------------------------------

    if (!engine.initialize(config))
    {
        std::cerr << "Failed to initialize Shooter engine."
            << std::endl;

        return -1;
    }


    // --------------------------------------------------------
    // Load background texture
    // --------------------------------------------------------

    SDLGameEngine::Texture* background =
        engine.getResourceManager().loadTexture("galaxy2.bmp");

    if (background == nullptr)
    {
        std::cerr << "Failed to load galaxy2.bmp!"
            << std::endl;

        engine.shutdown();

        return -1;
    }


    std::cout << "Background loaded successfully!" << std::endl;

    std::cout << "Image dimensions: "
        << background->getWidth()
        << " x "
        << background->getHeight()
        << std::endl;


    // --------------------------------------------------------
    // Define background destination
    // --------------------------------------------------------

    const SDLGameEngine::Rectangle backgroundRectangle = {
        0.0f,
        0.0f,
        static_cast<float>(config.width),
        static_cast<float>(config.height)
    };


    // --------------------------------------------------------
    // Main game loop
    // --------------------------------------------------------

    engine.run(
        [background, backgroundRectangle](
            SDLGameEngine::Renderer& renderer
            )
        {
            // Draw the background across the entire window.

            renderer.drawTexture(
                *background,
                backgroundRectangle
            );
        }
    );


    // Engine destructor will release its resources.
    // In particular, textures are destroyed before
    // the OpenGL context.

    return 0;
}
