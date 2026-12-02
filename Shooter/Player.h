#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"
#include "SDLGameEngine/SpriteAnimation.h"

namespace Shooter {

    class Player final {
    public:

        Player(
            const SDLGameEngine::Texture& texture,
            int windowWidth,
            int windowHeight
        );

        void update(
            float deltaTime,
            const SDLGameEngine::InputState& input
        );

        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        float getX() const noexcept {
            return m_x;
        }

        float getY() const noexcept {
            return m_y;
        }

        float getCenterX() const noexcept {
            return m_x + shipWidth * 0.5f;
        }

        float getCenterY() const noexcept {
            return m_y + shipHeight * 0.5f;
        }

        float getTopY() const noexcept {
            return m_y;
        }

        void setPosition(float x, float y) noexcept;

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

        const SDLGameEngine::Texture& m_texture;

        float m_windowWidth;
        float m_windowHeight;

        float m_x;
        float m_y;

        Direction m_direction = Direction::Idle;

        // Initial frame: neutral spaceship.
        SDLGameEngine::SpriteAnimation m_animation{
            3,
            1,
            frameDuration,
            false
        };

        void setDirection(Direction direction);

        void updateAnimation(float deltaTime);
    };

} // namespace Shooter