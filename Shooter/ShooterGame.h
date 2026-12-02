#pragma once

#include "SDLGameEngine/Game.h"
#include "SDLGameEngine/Texture.h"

namespace Shooter {

    class ShooterGame final : public SDLGameEngine::Game {
    public:
        SDLGameEngine::EngineConfig config() const override;

        void setup(SDLGameEngine::Engine& engine) override;

        std::unique_ptr<SDLGameEngine::Level>
            create_first_level() override;

    private:
        SDLGameEngine::Texture* m_background = nullptr;
        SDLGameEngine::Texture* m_blocks = nullptr;
        SDLGameEngine::Texture* m_ship = nullptr;
        SDLGameEngine::Texture* m_projectile = nullptr;

        SDLGameEngine::Texture* m_loner = nullptr;
        SDLGameEngine::Texture* m_enemyProjectile = nullptr;
        SDLGameEngine::Texture* m_rusher = nullptr;
        SDLGameEngine::Texture* m_explosion = nullptr;

        static constexpr int windowWidth = 800;
        static constexpr int windowHeight = 600;
    };

} // namespace Shooter