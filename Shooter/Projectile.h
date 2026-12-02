#pragma once

#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/Texture.h"

namespace Shooter {

    class Projectile final {
    public:

        static constexpr float width = 6.0f;
        static constexpr float height = 11.0f;

        Projectile(
            const SDLGameEngine::Texture& texture,
            float x,
            float y
        );

        void update(float deltaTime);

        void render(
            SDLGameEngine::Renderer& renderer
        ) const;

        bool isOffScreen(float windowHeight) const noexcept;

        // Centre position used by the Box2D sensor.
        float getCenterX() const noexcept {
            return m_x + width * 0.5f;
        }

        float getCenterY() const noexcept {
            return m_y + height * 0.5f;
        }


    private:

        // Visible missile region inside missile.bmp.
        static constexpr float sourceX = 5.0f;
        static constexpr float sourceY = 0.0f;
        static constexpr float sourceWidth = 6.0f;
        static constexpr float sourceHeight = 11.0f;

        static constexpr float movementSpeed = 600.0f;

        const SDLGameEngine::Texture& m_texture;

        float m_x;
        float m_y;
    };

} // namespace Shooter
