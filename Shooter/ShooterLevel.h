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

        void fireProjectile();
        void updateProjectiles(float deltaTime);

        void fireEnemyProjectile();
        void updateEnemyProjectiles(float deltaTime);

        void spawnRusher();
        void updateRushers(float deltaTime);

        // Keep Box2D body positions in sync with their game objects.
        void updatePhysicsBodies();

        void processCollisionEvents();

        void addExplosion(float centerX, float centerY);
        void updateExplosions(float deltaTime);
        void renderExplosions(SDLGameEngine::Renderer& renderer);

        // Remove game objects together with their associated Box2D bodies.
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

        // The level owns this physics world and its bodies.
        SDLGameEngine::PhysicsWorld m_physicsWorld;

        int m_windowWidth;
        int m_windowHeight;

        Player m_player;

        Loner m_loner;
        bool m_lonerAlive = true;

        // Persistent actors keep their Box2D body identifiers.
        SDLGameEngine::PhysicsBodyId m_playerPhysicsBody{};
        SDLGameEngine::PhysicsBodyId m_lonerPhysicsBody{};

        std::vector<std::unique_ptr<Rusher>> m_rushers;

        std::vector<std::unique_ptr<Projectile>> m_projectiles;

        std::vector<std::unique_ptr<EnemyProjectile>>
            m_enemyProjectiles;

        // Each temporary game object is associated with its Box2D body.
        std::unordered_map<const Rusher*, SDLGameEngine::PhysicsBodyId>
            m_rusherPhysicsBodies;

        std::unordered_map<const Projectile*, SDLGameEngine::PhysicsBodyId>
            m_projectilePhysicsBodies;

        std::unordered_map<const EnemyProjectile*, SDLGameEngine::PhysicsBodyId>
            m_enemyProjectilePhysicsBodies;

        std::vector<Explosion> m_explosions;

        static constexpr float explosionSize = 64.0f;
        static constexpr float explosionFrameDuration = 0.07f;
        static constexpr int explosionFrameCount = 10;
        static constexpr int explosionFramesPerRow = 5;

        float m_fireTimer = 0.0f;

        static constexpr float fireInterval = 0.25f;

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

}