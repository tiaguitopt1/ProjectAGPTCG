#include "EnemyProjectile.h"

#include <cmath>

namespace Shooter {

    EnemyProjectile::EnemyProjectile(
        const SDLGameEngine::Texture& texture,
        float startX,
        float startY,
        float targetX,
        float targetY
    )
        : m_texture(texture),
        m_x(startX - width * 0.5f),
        m_y(startY - height * 0.5f)
    {
        const float directionX = targetX - startX;
        const float directionY = targetY - startY;

        const float length = std::sqrt(
            directionX * directionX +
            directionY * directionY
        );

        if (length > 0.0f) {

            // Normalizing the direction keeps diagonal movement at the same speed.
            m_velocityX =
                (directionX / length) * movementSpeed;

            m_velocityY =
                (directionY / length) * movementSpeed;
        }
        else {

            // Move down if the start and target positions are identical.
            m_velocityY = movementSpeed;
        }
    }


    void EnemyProjectile::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // The projectile keeps moving towards the player's position at firing time.
        m_x += m_velocityX * deltaTime;
        m_y += m_velocityY * deltaTime;

        // Pass the rotation to the Renderer to rotate the sprite.
        constexpr float fullRotation = 6.28318530718f;
        m_rotationRadians += rotationSpeed * deltaTime;

        if (m_rotationRadians >= fullRotation) {
            m_rotationRadians = std::fmod(m_rotationRadians, fullRotation);
        }

        m_animationTimer += deltaTime;

        while (m_animationTimer >= frameDuration) {

            m_animationTimer -= frameDuration;

            m_currentFrame =
                (m_currentFrame + 1) % totalFrames;
        }
    }


    void EnemyProjectile::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        // EnWeap6.bmp contains eight 16x16 frames.
        const SDLGameEngine::Rectangle source = {
            static_cast<float>(m_currentFrame) * width,
            0.0f,
            width,
            height
        };

        const SDLGameEngine::Rectangle destination = {
            m_x,
            m_y,
            width,
            height
        };

        renderer.drawTexture(
            m_texture,
            source,
            destination,
            m_rotationRadians
        );
    }


    bool EnemyProjectile::isOffScreen(
        float windowWidth,
        float windowHeight
    ) const noexcept {

        return m_x + width <= 0.0f ||
            m_x >= windowWidth ||
            m_y + height <= 0.0f ||
            m_y >= windowHeight;
    }

}