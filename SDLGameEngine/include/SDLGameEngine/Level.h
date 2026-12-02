#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Renderer.h"

namespace SDLGameEngine {

    class Level {
    public:
        virtual ~Level() = default;

        // deltaTime is measured in seconds.
        virtual void update(float deltaTime) = 0;

        // Keeps compatibility with levels that do not need input.
        virtual void update(
            float deltaTime,
            const InputState& /*input*/
        ) {
            update(deltaTime);
        }

        virtual void render(Renderer& renderer) = 0;
    };

}