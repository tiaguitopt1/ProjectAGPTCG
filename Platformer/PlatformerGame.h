
#pragma once

#include "SDLGameEngine/Game.h"

namespace Platformer {

    class PlatformerGame final : public SDLGameEngine::Game {
    public:
        SDLGameEngine::EngineConfig config() const override;

        std::unique_ptr<SDLGameEngine::Level>
            create_first_level() override;
    };

} // namespace Platformer
