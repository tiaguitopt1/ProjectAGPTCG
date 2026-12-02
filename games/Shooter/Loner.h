#pragma once

#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"

namespace Shooter {

    class Loner final {
    public:

        Loner(
            const SDLGameEngine::Texture& texture,
            int windowWidth,
            float initialY
        );

        // Update horizontal movement, animation and firing timer.
        void update(float deltaTime);

        // Render the Loner.
        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        // Returns true once when a shot is ready.
        bool consumeFireRequest() noexcept;

        // Position information used for physics and projectiles.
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

        // ResourceManager owns the actual texture.
        const SDLGameEngine::Texture& m_texture;

        float m_windowWidth;

        float m_x;
        float m_y;

        // 1 = moving right, -1 = moving left.
        float m_direction = 1.0f;

        // Animation.
        float m_animationTimer = 0.0f;
        int m_currentFrame = 0;

        // Firing.
        float m_fireTimer = 0.0f;
        bool m_fireRequested = false;
    };

} // namespace Shooter