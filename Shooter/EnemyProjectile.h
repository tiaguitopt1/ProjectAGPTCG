#pragma once

#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"

namespace Shooter {

    class EnemyProjectile final {
    public:

        static constexpr float width = 16.0f;
        static constexpr float height = 16.0f;

        EnemyProjectile(
            const SDLGameEngine::Texture& texture,
            float startX,
            float startY,
            float targetX,
            float targetY
        );

        // Move towards the target position.
        void update(float deltaTime);

        // Render the animated projectile.
        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        // Check whether the projectile has left the window.
        bool isOffScreen(
            float windowWidth,
            float windowHeight
        ) const noexcept;

        // Centre position used by the Box2D sensor.
        float getCenterX() const noexcept {
            return m_x + width * 0.5f;
        }

        float getCenterY() const noexcept {
            return m_y + height * 0.5f;
        }


    private:

        static constexpr float movementSpeed = 240.0f;
        static constexpr float rotationSpeed = 3.0f;

        static constexpr int totalFrames = 8;
        static constexpr float frameDuration = 0.08f;

        const SDLGameEngine::Texture& m_texture;

        float m_x;
        float m_y;

        float m_velocityX = 0.0f;
        float m_velocityY = 0.0f;
        float m_rotationRadians = 0.0f;

        float m_animationTimer = 0.0f;
        int m_currentFrame = 0;
    };

} // namespace Shooter
