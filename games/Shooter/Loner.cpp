#include "Loner.h"

namespace Shooter {

    // ============================================================
    // CONSTRUCTOR
    // ============================================================

    Loner::Loner(
        const SDLGameEngine::Texture& texture,
        int windowWidth,
        float initialY
    )
        : m_texture(texture),
        m_windowWidth(static_cast<float>(windowWidth)),
        m_x(
            (static_cast<float>(windowWidth) - width) * 0.5f
        ),
        m_y(initialY)
    {
    }


    // ============================================================
    // UPDATE
    // ============================================================

    void Loner::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // --------------------------------------------------------
        // Horizontal movement
        // --------------------------------------------------------

        m_x += m_direction * horizontalSpeed * deltaTime;

        const float maxX = m_windowWidth - width;

        // Reverse direction when reaching the window boundaries.
        if (m_x <= 0.0f) {
            m_x = 0.0f;
            m_direction = 1.0f;
        }
        else if (m_x >= maxX) {
            m_x = maxX;
            m_direction = -1.0f;
        }

        // --------------------------------------------------------
        // Animation
        // --------------------------------------------------------

        m_animationTimer += deltaTime;

        while (m_animationTimer >= animationFrameDuration) {

            m_animationTimer -= animationFrameDuration;

            m_currentFrame =
                (m_currentFrame + 1) % totalFrames;
        }

        // --------------------------------------------------------
        // Firing timer
        // --------------------------------------------------------

        m_fireTimer += deltaTime;

        while (m_fireTimer >= fireInterval) {

            m_fireTimer -= fireInterval;

            m_fireRequested = true;
        }
    }


    // ============================================================
    // CONSUME FIRE REQUEST
    // ============================================================

    bool Loner::consumeFireRequest() noexcept {

        if (!m_fireRequested) {
            return false;
        }

        m_fireRequested = false;

        return true;
    }


    // ============================================================
    // RENDER
    // ============================================================

    void Loner::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        // LonerA.bmp contains a 4x4 sprite sheet.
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

} // namespace Shooter