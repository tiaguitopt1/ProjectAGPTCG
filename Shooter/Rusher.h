#pragma once

#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"
#include "SDLGameEngine/SpriteAnimation.h"

namespace Shooter {

    class Rusher final {
    public:

        Rusher(
            const SDLGameEngine::Texture& texture,
            float initialX,
            float initialY
        );

        void update(float deltaTime);

        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        bool isOffScreen(float windowHeight) const noexcept;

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
        static constexpr float height = 32.0f;

        static constexpr float movementSpeed = 120.0f;

        static constexpr float frameDuration = 0.10f;

        static constexpr int totalFrames = 24;
        static constexpr int framesPerRow = 4;

        const SDLGameEngine::Texture& m_texture;

        float m_x;
        float m_y;

        // Continuous 24-frame animation.
        SDLGameEngine::SpriteAnimation m_animation{
            0,
            totalFrames,
            frameDuration,
            true
        };
    };

} // namespace Shooter