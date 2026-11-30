
#pragma once

#include "SDLGameEngine/Renderer.h"

namespace SDLGameEngine {

    class Level {
    public:
        virtual ~Level() = default;

        // Update the level's state.
        // deltaTime is measured in seconds.
        virtual void update(float deltaTime) = 0;

        // Render everything belonging to this level.
        virtual void render(Renderer& renderer) = 0;
    };

} // namespace SDLGameEngine
