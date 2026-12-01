#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Level.h"
#include "SDLGameEngine/ScrollingLayer.h"

#include "Player.h"
#include "Projectile.h"
#include "Loner.h"
#include "EnemyProjectile.h"
#include "Rusher.h"

#include <memory>
#include <vector>

namespace Shooter {

    class ShooterLevel final : public SDLGameEngine::Level {
    public:
        ShooterLevel(
            const SDLGameEngine::Texture& background,
            const SDLGameEngine::Texture& blocks,
            const SDLGameEngine::Texture& playerTexture,
            const SDLGameEngine::Texture& projectileTexture,
            const SDLGameEngine::Texture& lonerTexture,
            const SDLGameEngine::Texture& enemyProjectileTexture,
            const SDLGameEngine::Texture& rusherTexture,
            int windowWidth,
            int windowHeight
        );

        void update(float deltaTime) override;

        void update(
            float deltaTime,
            const SDLGameEngine::InputState& input
        ) override;

        void render(SDLGameEngine::Renderer& renderer) override;

    private:

        // Player projectile management.
        void fireProjectile();

        void updateProjectiles(float deltaTime);


        // Enemy projectile management.
        void fireEnemyProjectile();

        void updateEnemyProjectiles(float deltaTime);


        // Rusher management.
        void spawnRusher();

        void updateRushers(float deltaTime);


        // Textures are owned by the ResourceManager.
        const SDLGameEngine::Texture& m_background;
        const SDLGameEngine::Texture& m_blocks;
        const SDLGameEngine::Texture& m_projectileTexture;
        const SDLGameEngine::Texture& m_lonerTexture;
        const SDLGameEngine::Texture& m_enemyProjectileTexture;
        const SDLGameEngine::Texture& m_rusherTexture;

        int m_windowWidth;
        int m_windowHeight;

        Player m_player;

        // Enemy.
        Loner m_loner;

        // Active Rushers.
        std::vector<std::unique_ptr<Rusher>> m_rushers;

        // Active player projectiles.
        std::vector<std::unique_ptr<Projectile>> m_projectiles;

        // Active enemy projectiles.
        std::vector<std::unique_ptr<EnemyProjectile>>
            m_enemyProjectiles;

        // Player firing timer.
        float m_fireTimer = 0.0f;

        static constexpr float fireInterval = 0.25f;

        // Rusher spawning timer.
        float m_rusherSpawnTimer = 5.0f;

        static constexpr float rusherSpawnInterval = 10.0f;

        SDLGameEngine::Rectangle m_backgroundSource{};
        SDLGameEngine::Rectangle m_backgroundDestination{};

        SDLGameEngine::ScrollingLayer m_leftWallLayer;
        SDLGameEngine::ScrollingLayer m_rightWallLayer;
        SDLGameEngine::ScrollingLayer m_obstacleLayer;

        SDLGameEngine::ScrollingLayer m_leftForegroundLayer;
        SDLGameEngine::ScrollingLayer m_rightForegroundLayer;
    };

} // namespace Shooter