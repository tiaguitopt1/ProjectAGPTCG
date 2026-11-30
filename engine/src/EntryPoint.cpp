
#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "SDLGameEngine/Game.h"
#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/Level.h"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

int main() {

#if defined(_MSC_VER) && defined(_DEBUG)

    // Enable the MSVC Debug CRT memory leak check.
    int debugFlags = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);

    debugFlags |= _CRTDBG_ALLOC_MEM_DF;
    debugFlags |= _CRTDBG_LEAK_CHECK_DF;

    _CrtSetDbgFlag(debugFlags);

#endif

    try {

        // Create the game first.
        // It must outlive the Engine.
        std::unique_ptr<SDLGameEngine::Game> game =
            SDLGameEngine::create_game();

        if (!game) {
            throw std::runtime_error(
                "The game factory returned a null game."
            );
        }

        // The Engine initializes itself using the game's configuration.
        SDLGameEngine::Engine engine(game->config());

        // Give the game access to the initialized Engine.
        game->setup(engine);

        // Create and run the first level.
        std::unique_ptr<SDLGameEngine::Level> firstLevel =
            game->create_first_level();

        if (!firstLevel) {
            throw std::runtime_error(
                "The game did not create a valid first level."
            );
        }

        engine.run(std::move(firstLevel));

        return EXIT_SUCCESS;
    }
    catch (const std::exception& exception) {

        std::cerr << "SDLGameEngine error: "
            << exception.what()
            << std::endl;

        return EXIT_FAILURE;
    }
    catch (...) {

        std::cerr << "SDLGameEngine encountered an unknown error."
            << std::endl;

        return EXIT_FAILURE;
    }
}
