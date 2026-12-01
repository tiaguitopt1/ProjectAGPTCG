#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Level.h"
#include "SDLGameEngine/ScrollingLayer.h"

#include "Player.h"

namespace Shooter {

    class ShooterLevel final : public SDLGameEngine::Level {
    public:
        ShooterLevel(
            const SDLGameEngine::Texture& background,
            const SDLGameEngine::Texture& blocks,
            const SDLGameEngine::Texture& playerTexture,
            int windowWidth,
            int windowHeight
        );

        // Update without input (kept for compatibility).
        void update(float deltaTime) override;

        // Update with the current input snapshot.
        void update(
            float deltaTime,
            const SDLGameEngine::InputState& input
        ) override;

        void render(SDLGameEngine::Renderer& renderer) override;

    private:
        // These textures are owned by the Engine's ResourceManager.
        // ShooterLevel only keeps references to them.
        const SDLGameEngine::Texture& m_background;
        const SDLGameEngine::Texture& m_blocks;

        int m_windowWidth;

        // The Player owns its position and animation state.
        // The actual ship texture remains owned by ResourceManager.
        Player m_player;

        SDLGameEngine::Rectangle m_backgroundSource{};
        SDLGameEngine::Rectangle m_backgroundDestination{};

        SDLGameEngine::ScrollingLayer m_leftWallLayer;
        SDLGameEngine::ScrollingLayer m_rightWallLayer;
        SDLGameEngine::ScrollingLayer m_obstacleLayer;

        SDLGameEngine::ScrollingLayer m_leftForegroundLayer;
        SDLGameEngine::ScrollingLayer m_rightForegroundLayer;
    };

} // namespace Shooter