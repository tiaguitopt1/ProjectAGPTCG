#include "Rusher.h"

namespace Shooter {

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


    void Rusher::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // Vertical movement.
        m_y += movementSpeed * deltaTime;

        // Update the looping sprite animation.
        m_animation.update(deltaTime);
    }


    void Rusher::render(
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


    bool Rusher::isOffScreen(
        float windowHeight
    ) const noexcept {

        return m_y >= windowHeight;
    }

} // namespace Shooter