#include "PlatformerGame.h"
#include "PlatformerLevel.h"

#include <memory>

namespace Platformer {

    SDLGameEngine::EngineConfig PlatformerGame::config() const {

        SDLGameEngine::EngineConfig config;

        config.title = "Platformer";

        return config;
    }


    std::unique_ptr<SDLGameEngine::Level>
        PlatformerGame::create_first_level() {

        return std::make_unique<PlatformerLevel>();
    }

}


// Each executable provides its own game factory.
namespace SDLGameEngine {

    std::unique_ptr<Game> create_game() {
        return std::make_unique<Platformer::PlatformerGame>();
    }

}