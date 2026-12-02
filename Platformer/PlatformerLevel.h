
#pragma once

#include "SDLGameEngine/Level.h"

namespace Platformer {

    class PlatformerLevel final : public SDLGameEngine::Level {
    public:
        void update(float deltaTime) override;

        void render(SDLGameEngine::Renderer& renderer) override;
    };

} // namespace Platformer
