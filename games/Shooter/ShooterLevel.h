#pragma once

#include "SDLGameEngine/InputState.h"
#include "SDLGameEngine/Level.h"
#include "SDLGameEngine/PhysicsWorld.h"
#include "SDLGameEngine/ScrollingLayer.h"

#include "Player.h"
#include "Projectile.h"
#include "Loner.h"
#include "EnemyProjectile.h"
#include "Rusher.h"

#include <memory>
#include <unordered_map>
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
            const SDLGameEngine::Texture& explosionTexture,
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

        struct Explosion {
            float centerX = 0.0f;
            float centerY = 0.0f;
            float animationTimer = 0.0f;
            int currentFrame = 0;
        };

        // Player projectile management.
        void fireProjectile();

        void updateProjectiles(float deltaTime);


        // Enemy projectile management.
        void fireEnemyProjectile();

        void updateEnemyProjectiles(float deltaTime);


        // Rusher management.
        void spawnRusher();

        void updateRushers(float deltaTime);


        // Synchronize Box2D sensor positions with game objects.
        void updatePhysicsBodies();

        // Create and update Box2D sensors for the foreground scenery.
        void createForegroundPhysicsBodies(
            const SDLGameEngine::ScrollingLayer& layer,
            std::vector<SDLGameEngine::PhysicsBodyId>& bodies
        );

        void updateForegroundPhysicsBodies(
            const SDLGameEngine::ScrollingLayer& layer,
            const std::vector<SDLGameEngine::PhysicsBodyId>& bodies
        );

        // Push the player outside a foreground sprite after Box2D reports contact.
        bool resolveForegroundCollision(
            SDLGameEngine::PhysicsBodyId body
        );

        // Process contacts reported by Box2D sensor events.
        void processCollisionEvents();

        // Explosion animation management.
        void addExplosion(float centerX, float centerY);
        void updateExplosions(float deltaTime);
        void renderExplosions(SDLGameEngine::Renderer& renderer);

        // Remove objects and their associated Box2D sensor bodies.
        void destroyPlayerProjectile(const Projectile* projectile);
        void destroyEnemyProjectile(const EnemyProjectile* projectile);
        void destroyRusher(const Rusher* rusher);
        void destroyLoner();


        // Textures are owned by the ResourceManager.
        const SDLGameEngine::Texture& m_background;
        const SDLGameEngine::Texture& m_blocks;
        const SDLGameEngine::Texture& m_projectileTexture;
        const SDLGameEngine::Texture& m_enemyProjectileTexture;
        const SDLGameEngine::Texture& m_rusherTexture;
        const SDLGameEngine::Texture& m_explosionTexture;

        // Physics implementation is owned by the engine.
        SDLGameEngine::PhysicsWorld m_physicsWorld;

        int m_windowWidth;
        int m_windowHeight;

        Player m_player;

        // Enemy.
        Loner m_loner;
        bool m_lonerAlive = true;

        // Physics bodies for persistent actors.
        SDLGameEngine::PhysicsBodyId m_playerPhysicsBody{};
        SDLGameEngine::PhysicsBodyId m_lonerPhysicsBody{};

        // Active Rushers.
        std::vector<std::unique_ptr<Rusher>> m_rushers;

        // Active player projectiles.
        std::vector<std::unique_ptr<Projectile>> m_projectiles;

        // Active enemy projectiles.
        std::vector<std::unique_ptr<EnemyProjectile>>
            m_enemyProjectiles;

        // Map each temporary game object to its Box2D body identifier.
        std::unordered_map<const Rusher*, SDLGameEngine::PhysicsBodyId>
            m_rusherPhysicsBodies;

        std::unordered_map<const Projectile*, SDLGameEngine::PhysicsBodyId>
            m_projectilePhysicsBodies;

        std::unordered_map<const EnemyProjectile*, SDLGameEngine::PhysicsBodyId>
            m_enemyProjectilePhysicsBodies;

        // Box2D sensors for the two foreground scenery layers.
        // Each vector follows the corresponding ScrollingLayer sprite order.
        std::vector<SDLGameEngine::PhysicsBodyId>
            m_leftForegroundPhysicsBodies;

        std::vector<SDLGameEngine::PhysicsBodyId>
            m_rightForegroundPhysicsBodies;

        // Active visual explosion effects.
        std::vector<Explosion> m_explosions;

        static constexpr float explosionSize = 64.0f;
        static constexpr float explosionFrameDuration = 0.07f;
        static constexpr int explosionFrameCount = 10;
        static constexpr int explosionFramesPerRow = 5;

        // Player firing timer.
        float m_fireTimer = 0.0f;

        static constexpr float fireInterval = 0.25f;

        // Rusher spawning timer.
        float m_rusherSpawnTimer = 0.0f;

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
