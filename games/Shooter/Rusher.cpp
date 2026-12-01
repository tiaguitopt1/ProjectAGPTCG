#include "Rusher.h"

namespace Shooter {

    // ============================================================
    // CONSTRUCTOR
    // ============================================================

    Rusher::Rusher(
        const SDLGameEngine::Texture& texture,
        float initialX,
        float initialY
    )
        : m_texture(texture),
        m_x(initialX),
        m_y(initialY)
    {
    }


    // ============================================================
    // UPDATE
    // ============================================================

    void Rusher::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // --------------------------------------------------------
        // Vertical movement
        // --------------------------------------------------------

        // Move downwards.
        m_y += movementSpeed * deltaTime;


        // --------------------------------------------------------
        // Animation
        // --------------------------------------------------------

        m_animationTimer += deltaTime;

        while (m_animationTimer >= frameDuration) {

            m_animationTimer -= frameDuration;

            // Advance through all 24 frames.
            m_currentFrame =
                (m_currentFrame + 1) % totalFrames;
        }
    }


    // ============================================================
    // RENDER
    // ============================================================

    void Rusher::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        // Calculate the current frame position.
        // Sprite sheet: 4 columns x 6 rows.
        const float sourceX =
            static_cast<float>(
                m_currentFrame % framesPerRow
                ) * width;

        const float sourceY =
            static_cast<float>(
                m_currentFrame / framesPerRow
                ) * height;

        const SDLGameEngine::Rectangle source = {
            sourceX,
            sourceY,
            width,
            height
        };

        // Destination position on the screen.
        const SDLGameEngine::Rectangle destination = {
            m_x,
            m_y,
            width,
            height
        };

        renderer.drawTexture(
            m_texture,
            source,
            destination
        );
    }


    // ============================================================
    // SCREEN BOUNDARY CHECK
    // ============================================================

    bool Rusher::isOffScreen(
        float windowHeight
    ) const noexcept {

        // The entire Rusher has passed the bottom edge.
        return m_y >= windowHeight;
    }

} // namespace Shooter