#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Renderer.h"

namespace SDLGameEngine {

    class Level {
    public:
        virtual ~Level() = default;

        // Update the level's state.
        // deltaTime is measured in seconds.
        virtual void update(float deltaTime) = 0;

        // Input-aware update.
        // The default implementation preserves compatibility with
        // levels that do not need keyboard input yet.
        virtual void update(
            float deltaTime,
            const InputState& /*input*/
        ) {
            update(deltaTime);
        }

        // Render everything belonging to this level.
        virtual void render(Renderer& renderer) = 0;
    };

} // namespace SDLGameEngine