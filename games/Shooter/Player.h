#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"

namespace Shooter {

    class Player final {
    public:

        Player(
            const SDLGameEngine::Texture& texture,
            int windowWidth,
            int windowHeight
        );

        // Update horizontal and vertical movement.
        void update(
            float deltaTime,
            const SDLGameEngine::InputState& input
        );

        // Render the player ship.
        void render(
            SDLGameEngine::Renderer& renderer
        ) const;


    private:

        enum class Direction {
            Idle,
            Left,
            Right
        };

        static constexpr float shipWidth = 64.0f;
        static constexpr float shipHeight = 64.0f;

        static constexpr float movementSpeed = 400.0f;
        static constexpr float bottomMargin = 24.0f;

        static constexpr float frameDuration = 0.10f;

        // The ResourceManager owns the actual texture.
        const SDLGameEngine::Texture& m_texture;

        float m_windowWidth;
        float m_windowHeight;

        float m_x;
        float m_y;

        Direction m_direction = Direction::Idle;

        float m_frameTime = 0.0f;

        // Frame 3 is the neutral ship position.
        int m_currentFrame = 3;

        void setDirection(Direction direction);

        void updateAnimation(float deltaTime);
    };

} // namespace Shooter