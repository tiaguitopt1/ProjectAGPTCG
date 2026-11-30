
#pragma once

#include "SDLGameEngine/Game.h"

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

        static constexpr int windowWidth = 800;
        static constexpr int windowHeight = 600;
    };

} // namespace Shooter
