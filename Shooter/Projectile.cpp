#include "Projectile.h"

namespace Shooter {

    // ============================================================
    // CONSTRUCTOR
    // ============================================================

    Projectile::Projectile(
        const SDLGameEngine::Texture& texture,
        float x,
        float y
    )
        : m_texture(texture),
        m_x(x),
        m_y(y)
    {
    }


    // ============================================================
    // UPDATE
    // ============================================================

    void Projectile::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // Move upwards.
        m_y -= movementSpeed * deltaTime;
    }


    // ============================================================
    // RENDER
    // ============================================================

    void Projectile::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        const SDLGameEngine::Rectangle source = {
            sourceX,
            sourceY,
            sourceWidth,
            sourceHeight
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


    // ============================================================
    // SCREEN BOUNDARY CHECK
    // ============================================================

    bool Projectile::isOffScreen(
        float windowHeight
    ) const noexcept {

        return m_y + height <= 0.0f ||
            m_y >= windowHeight;
    }

} // namespace Shooter