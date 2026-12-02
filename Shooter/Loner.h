#pragma once

#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"
#include "SDLGameEngine/SpriteAnimation.h"

namespace Shooter {

    class Loner final {
    public:

        Loner(
            const SDLGameEngine::Texture& texture,
            int windowWidth,
            float initialY
        );

        void update(float deltaTime);

        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        bool consumeFireRequest() noexcept;

        float getCenterX() const noexcept {
            return m_x + width * 0.5f;
        }

        float getCenterY() const noexcept {
            return m_y + height * 0.5f;
        }

        float getCollisionWidth() const noexcept {
            return width;
        }

        float getCollisionHeight() const noexcept {
            return height;
        }

    private:

        static constexpr float width = 64.0f;
        static constexpr float height = 64.0f;

        static constexpr float horizontalSpeed = 120.0f;

        static constexpr float animationFrameDuration = 0.10f;

        static constexpr float fireInterval = 2.0f;

        static constexpr int totalFrames = 16;
        static constexpr int framesPerRow = 4;

        const SDLGameEngine::Texture& m_texture;

        float m_windowWidth;

        float m_x;
        float m_y;

        float m_direction = 1.0f;

        // Continuous 16-frame animation.
        SDLGameEngine::SpriteAnimation m_animation{
            0,
            totalFrames,
            animationFrameDuration,
            true
        };

        float m_fireTimer = 0.0f;
        bool m_fireRequested = false;
    };

} // namespace Shooter