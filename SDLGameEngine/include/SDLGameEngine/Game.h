#pragma once

#include <memory>

#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/Level.h"

namespace SDLGameEngine {

    class Game {
    public:
        virtual ~Game() = default;

        virtual EngineConfig config() const {
            return {};
        }

        // Called after the engine has been initialized.
        virtual void setup(Engine&) {
        }

        // The engine takes ownership of the returned level.
        virtual std::unique_ptr<Level> create_first_level() = 0;
    };

    // Each game provides its own implementation of this factory.
    std::unique_ptr<Game> create_game();

}