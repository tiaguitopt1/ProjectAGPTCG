#include "Loner.h"

namespace Shooter {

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


    void Loner::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // Horizontal movement.
        m_x += m_direction * horizontalSpeed * deltaTime;

        const float maxX = m_windowWidth - width;

        if (m_x <= 0.0f) {
            m_x = 0.0f;
            m_direction = 1.0f;
        }
        else if (m_x >= maxX) {
            m_x = maxX;
            m_direction = -1.0f;
        }

        // Update the looping sprite animation.
        m_animation.update(deltaTime);

        // Enemy firing timer.
        m_fireTimer += deltaTime;

        while (m_fireTimer >= fireInterval) {

            m_fireTimer -= fireInterval;

            m_fireRequested = true;
        }
    }


    bool Loner::consumeFireRequest() noexcept {

        if (!m_fireRequested) {
            return false;
        }

        m_fireRequested = false;

        return true;
    }


    void Loner::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        const int currentFrame =
            m_animation.getCurrentFrame();

        const float sourceX =
            static_cast<float>(
                currentFrame % framesPerRow
                ) * width;

        const float sourceY =
            static_cast<float>(
                currentFrame / framesPerRow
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