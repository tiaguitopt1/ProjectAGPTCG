
#pragma once

#include <memory>

#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/Level.h"

namespace SDLGameEngine {

    class Game {
    public:
        virtual ~Game() = default;

        // Configuration needed to create the engine window.
        virtual EngineConfig config() const {
            return {};
        }

        // Called after the engine has been initialized.
        // Used for game-specific setup and resource preparation.
        virtual void setup(Engine&) {
        }

        // The first level that the engine will run.
        // The engine takes ownership of the returned level.
        virtual std::unique_ptr<Level> create_first_level() = 0;
    };

    // Declared by the engine and implemented separately by each game.
    std::unique_ptr<Game> create_game();

} // namespace SDLGameEngine
