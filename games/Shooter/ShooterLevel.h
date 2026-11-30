
#pragma once

#include "SDLGameEngine/Level.h"
#include "SDLGameEngine/ScrollingLayer.h"

namespace Shooter {

    class ShooterLevel final : public SDLGameEngine::Level {
    public:
        ShooterLevel(
            const SDLGameEngine::Texture& background,
            const SDLGameEngine::Texture& blocks,
            int windowWidth,
            int windowHeight
        );

        void update(float deltaTime) override;

        void render(SDLGameEngine::Renderer& renderer) override;

    private:
        // These textures are owned by the Engine's ResourceManager.
        // ShooterLevel only keeps references to them.
        const SDLGameEngine::Texture& m_background;
        const SDLGameEngine::Texture& m_blocks;

        int m_windowWidth;

        SDLGameEngine::Rectangle m_backgroundSource{};
        SDLGameEngine::Rectangle m_backgroundDestination{};

        SDLGameEngine::ScrollingLayer m_leftWallLayer;
        SDLGameEngine::ScrollingLayer m_rightWallLayer;
        SDLGameEngine::ScrollingLayer m_obstacleLayer;

        SDLGameEngine::ScrollingLayer m_leftForegroundLayer;
        SDLGameEngine::ScrollingLayer m_rightForegroundLayer;
    };

} // namespace Shooter
