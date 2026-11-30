
#include "PlatformerGame.h"
#include "PlatformerLevel.h"

#include <memory>

namespace Platformer {

    SDLGameEngine::EngineConfig PlatformerGame::config() const {

        SDLGameEngine::EngineConfig config;

        config.title = "Platformer";

        // Keep the default window size and background color.
        return config;
    }


    std::unique_ptr<SDLGameEngine::Level>
        PlatformerGame::create_first_level() {

        return std::make_unique<PlatformerLevel>();
    }

} // namespace Platformer


// Each game executable provides its own factory implementation.
namespace SDLGameEngine {

    std::unique_ptr<Game> create_game() {
        return std::make_unique<Platformer::PlatformerGame>();
    }

} // namespace SDLGameEngine
