#pragma once

#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"

namespace Shooter {

    class Rusher final {
    public:

        Rusher(
            const SDLGameEngine::Texture& texture,
            float initialX,
            float initialY
        );

        // Move vertically and update animation.
        void update(float deltaTime);

        // Render the Rusher.
        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        // Check whether the Rusher has left the bottom of the window.
        bool isOffScreen(float windowHeight) const noexcept;

        // Position information for collision detection.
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

        // ResourceManager owns the actual texture.
        const SDLGameEngine::Texture& m_texture;

        float m_x;
        float m_y;

        // Animation.
        float m_animationTimer = 0.0f;
        int m_currentFrame = 0;
    };

} // namespace Shooter