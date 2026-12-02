#include "ShooterLevel.h"

#include "SDLGameEngine/Texture.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>

namespace {

    // ------------------------------------------------------------
    // Movement settings
    // ------------------------------------------------------------

    constexpr float wallSpeed = 80.0f;

    constexpr float shortGapSeconds = 2.0f;

    constexpr float longGapSeconds = 6.0f;

    constexpr float obstacleSpeed = 80.0f;
    constexpr float obstacleSpacing = 260.0f;

    constexpr float foregroundSpeed = 120.0f;
    constexpr float foregroundSpacing = 40.0f;
    constexpr float foregroundScale = 1.25f;

    constexpr int foregroundSpritesPerSide = 20;

    // Initial Loner position.
    constexpr float lonerInitialY = 80.0f;

    // Initial Rusher position.
    constexpr float rusherInitialY = -32.0f;


    // ------------------------------------------------------------
    // Helper
    // ------------------------------------------------------------

    void requireSuccessfulOperation(
        bool success,
        const char* errorMessage
    ) {
        if (!success) {
            throw std::runtime_error(errorMessage);
        }
    }


    // ------------------------------------------------------------
    // Rusher spawn position
    // ------------------------------------------------------------

    float getRandomRusherX(int windowWidth) {

        constexpr float sideMargin = 160.0f;
        constexpr float rusherWidth = 64.0f;

        const float minimumX = sideMargin;

        const float maximumX = std::max(
            minimumX,
            static_cast<float>(windowWidth) -
            sideMargin -
            rusherWidth
        );

        static std::mt19937 randomEngine{
            std::random_device{}()
        };

        std::uniform_real_distribution<float> distribution(
            minimumX,
            maximumX
        );

        return distribution(randomEngine);
    }

}

namespace Shooter {

    using SDLGameEngine::Rectangle;
    using SDLGameEngine::Renderer;
    using SDLGameEngine::Texture;


    ShooterLevel::ShooterLevel(
        const Texture& background,
        const Texture& blocks,
        const Texture& playerTexture,
        const Texture& projectileTexture,
        const Texture& lonerTexture,
        const Texture& enemyProjectileTexture,
        const Texture& rusherTexture,
        const Texture& explosionTexture,
        int windowWidth,
        int windowHeight
    )
        : m_background(background),
        m_blocks(blocks),
        m_projectileTexture(projectileTexture),
        m_enemyProjectileTexture(enemyProjectileTexture),
        m_rusherTexture(rusherTexture),
        m_explosionTexture(explosionTexture),
        m_windowWidth(windowWidth),
        m_windowHeight(windowHeight),
        m_player(playerTexture, windowWidth, windowHeight),
        m_loner(lonerTexture, windowWidth, lonerInitialY),

        m_leftWallLayer(
            static_cast<float>(windowHeight),
            wallSpeed,
            0.0f
        ),

        m_rightWallLayer(
            static_cast<float>(windowHeight),
            wallSpeed,
            0.0f
        ),

        m_obstacleLayer(
            static_cast<float>(windowHeight),
            obstacleSpeed,
            obstacleSpacing
        ),

        m_leftForegroundLayer(
            static_cast<float>(windowHeight),
            foregroundSpeed,
            foregroundSpacing
        ),

        m_rightForegroundLayer(
            static_cast<float>(windowHeight),
            foregroundSpeed,
            foregroundSpacing
        )
    {
        // --------------------------------------------------------
        // Create physics sensors for persistent actors
        // --------------------------------------------------------

        m_playerPhysicsBody = m_physicsWorld.createBox(
            m_player.getCenterX(),
            m_player.getCenterY(),
            64.0f,
            64.0f
        );

        m_lonerPhysicsBody = m_physicsWorld.createBox(
            m_loner.getCenterX(),
            m_loner.getCenterY(),
            64.0f,
            64.0f
        );

        // --------------------------------------------------------
        // Background
        // --------------------------------------------------------

        m_backgroundSource = {
            0.0f,
            0.0f,
            static_cast<float>(m_background.getWidth()),
            static_cast<float>(m_background.getHeight())
        };

        m_backgroundDestination = {
            0.0f,
            0.0f,
            static_cast<float>(windowWidth),
            static_cast<float>(windowHeight)
        };


        // ========================================================
        // SIDE WALLS - TEXTURE SELECTION
        // ========================================================

        const Rectangle left1Source = {
            0.0f, 544.0f, 160.0f, 64.0f
        };

        const Rectangle left2Source = {
            94.0f, 1344.0f, 192.0f, 192.0f
        };

        const Rectangle left3Source = {
            0.0f, 480.0f, 160.0f, 64.0f
        };

        const Rectangle right1Source = {
            64.0f, 1472.0f, 160.0f, 64.0f
        };

        const Rectangle right2Source = {
            192.0f, 480.0f, 160.0f, 64.0f
        };


        // ========================================================
        // WALL MOVEMENT SETTINGS
        // ========================================================

        const float shortGapHeight =
            wallSpeed * shortGapSeconds;

        const float longGapHeight =
            wallSpeed * longGapSeconds;


        // ========================================================
        // LEFT WALL - MIXED FORMATION SEQUENCE
        // ========================================================

        requireSuccessfulOperation(
            m_leftWallLayer.addSprite(
                m_blocks,
                left3Source,
                { 0.0f, -128.0f, 160.0f, 64.0f }
            ),
            "Failed to add first left wall formation."
        );

        requireSuccessfulOperation(
            m_leftWallLayer.addSprite(
                m_blocks,
                left3Source,
                { 0.0f, -64.0f, 160.0f, 64.0f }
            ),
            "Failed to add second left wall formation."
        );

        requireSuccessfulOperation(
            m_leftWallLayer.addSpacer(
                0.0f,
                shortGapHeight
            ),
            "Failed to add left wall spacer."
        );

        requireSuccessfulOperation(
            m_leftWallLayer.addSprite(
                m_blocks,
                left1Source,
                { 0.0f, 160.0f, 160.0f, 64.0f }
            ),
            "Failed to add left wall formation."
        );

        requireSuccessfulOperation(
            m_leftWallLayer.addSpacer(
                224.0f,
                shortGapHeight
            ),
            "Failed to add left wall spacer."
        );

        requireSuccessfulOperation(
            m_leftWallLayer.addSprite(
                m_blocks,
                left2Source,
                { 0.0f, 384.0f, 192.0f, 192.0f }
            ),
            "Failed to add left wall formation."
        );

        requireSuccessfulOperation(
            m_leftWallLayer.addSpacer(
                576.0f,
                longGapHeight
            ),
            "Failed to add left wall long spacer."
        );


        // ========================================================
        // RIGHT WALL - MIXED FORMATION SEQUENCE
        // ========================================================

        requireSuccessfulOperation(
            m_rightWallLayer.addSprite(
                m_blocks,
                right2Source,
                { 640.0f, -128.0f, 160.0f, 64.0f }
            ),
            "Failed to add first right wall formation."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSprite(
                m_blocks,
                right2Source,
                { 640.0f, -64.0f, 160.0f, 64.0f }
            ),
            "Failed to add second right wall formation."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSpacer(
                0.0f,
                shortGapHeight
            ),
            "Failed to add right wall spacer."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSprite(
                m_blocks,
                right1Source,
                { 640.0f, 160.0f, 160.0f, 64.0f }
            ),
            "Failed to add right wall formation."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSpacer(
                224.0f,
                shortGapHeight
            ),
            "Failed to add right wall spacer."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSprite(
                m_blocks,
                right1Source,
                { 640.0f, 384.0f, 160.0f, 64.0f }
            ),
            "Failed to add right wall formation."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSprite(
                m_blocks,
                right2Source,
                { 640.0f, 448.0f, 160.0f, 64.0f }
            ),
            "Failed to add right wall formation."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSprite(
                m_blocks,
                right1Source,
                { 640.0f, 512.0f, 160.0f, 64.0f }
            ),
            "Failed to add right wall formation."
        );

        requireSuccessfulOperation(
            m_rightWallLayer.addSpacer(
                576.0f,
                longGapHeight
            ),
            "Failed to add right wall long spacer."
        );


        // ========================================================
        // CENTRAL OBSTACLES - TEXTURE SELECTION
        // ========================================================

        const Rectangle center1Source = {
            0.0f, 1472.0f, 64.0f, 64.0f
        };

        const Rectangle center2Source = {
            64.0f, 1344.0f, 32.0f, 64.0f
        };

        const Rectangle center3Source = {
            256.0f, 1504.0f, 32.0f, 32.0f
        };


        // ========================================================
        // CENTRAL OBSTACLES - SIX SPRITES
        // ========================================================

        const Rectangle center1Destination = {
            240.0f, -120.0f, 96.0f, 96.0f
        };

        const Rectangle center2Destination = {
            470.0f, -508.0f, 64.0f, 128.0f
        };

        const Rectangle center3Destination = {
            360.0f, -832.0f, 64.0f, 64.0f
        };

        const Rectangle center1Destination2 = {
            410.0f, -1188.0f, 96.0f, 96.0f
        };

        const Rectangle center2Destination2 = {
            250.0f, -1576.0f, 64.0f, 128.0f
        };

        const Rectangle center3Destination2 = {
            500.0f, -1900.0f, 64.0f, 64.0f
        };


        requireSuccessfulOperation(
            m_obstacleLayer.addSprite(
                m_blocks,
                center1Source,
                center1Destination
            ),
            "Failed to add first central obstacle."
        );

        requireSuccessfulOperation(
            m_obstacleLayer.addSprite(
                m_blocks,
                center2Source,
                center2Destination
            ),
            "Failed to add second central obstacle."
        );

        requireSuccessfulOperation(
            m_obstacleLayer.addSprite(
                m_blocks,
                center3Source,
                center3Destination
            ),
            "Failed to add third central obstacle."
        );

        requireSuccessfulOperation(
            m_obstacleLayer.addSprite(
                m_blocks,
                center1Source,
                center1Destination2
            ),
            "Failed to add fourth central obstacle."
        );

        requireSuccessfulOperation(
            m_obstacleLayer.addSprite(
                m_blocks,
                center2Source,
                center2Destination2
            ),
            "Failed to add fifth central obstacle."
        );

        requireSuccessfulOperation(
            m_obstacleLayer.addSprite(
                m_blocks,
                center3Source,
                center3Destination2
            ),
            "Failed to add sixth central obstacle."
        );


        std::cout << "Central obstacles: "
            << m_obstacleLayer.getSpriteCount()
            << std::endl;


        // ========================================================
        // FOREGROUND - TEXTURE SELECTION
        // ========================================================

        const Rectangle foregroundL1Source = {
            64.0f, 800.0f, 96.0f, 224.0f
        };

        const Rectangle foregroundL2Source = {
            0.0f, 96.0f, 224.0f, 192.0f
        };

        const Rectangle foregroundL3Source = {
            224.0f, 96.0f, 32.0f, 64.0f
        };

        const Rectangle foregroundL4Source = {
            416.0f, 1280.0f, 64.0f, 192.0f
        };

        const Rectangle foregroundL5Source = {
            0.0f, 672.0f, 192.0f, 64.0f
        };

        const Rectangle foregroundL6Source = {
            160.0f, 608.0f, 192.0f, 64.0f
        };


        const Rectangle foregroundR1Source = {
            320.0f, 320.0f, 128.0f, 64.0f
        };

        const Rectangle foregroundR2Source = {
            352.0f, 384.0f, 96.0f, 96.0f
        };

        const Rectangle foregroundR3Source = {
            128.0f, 384.0f, 128.0f, 96.0f
        };

        const Rectangle foregroundR4Source = {
            0.0f, 800.0f, 96.0f, 224.0f
        };


        // ========================================================
        // FOREGROUND SOURCE ARRAYS
        // ========================================================

        const Rectangle leftForegroundSources[] = {
            foregroundL1Source,
            foregroundL5Source,
            foregroundL2Source,
            foregroundL6Source,
            foregroundL4Source,
            foregroundL3Source
        };

        const Rectangle rightForegroundSources[] = {
            foregroundR4Source,
            foregroundR1Source,
            foregroundR2Source,
            foregroundR3Source
        };

        constexpr int leftSourceCount = 6;
        constexpr int rightSourceCount = 4;


        // ========================================================
        // BUILD LEFT FOREGROUND LAYER
        // ========================================================

        float leftNextY = 0.0f;

        for (int i = 0; i < foregroundSpritesPerSide; ++i) {

            const Rectangle& source =
                leftForegroundSources[i % leftSourceCount];

            const float width =
                source.width * foregroundScale;

            const float height =
                source.height * foregroundScale;

            leftNextY -= height;

            const Rectangle destination = {
                -24.0f,
                leftNextY,
                width,
                height
            };

            requireSuccessfulOperation(
                m_leftForegroundLayer.addSprite(
                    m_blocks,
                    source,
                    destination
                ),
                "Failed to add left foreground sprite."
            );

            leftNextY -= foregroundSpacing;
        }


        // ========================================================
        // BUILD RIGHT FOREGROUND LAYER
        // ========================================================

        float rightNextY = 0.0f;

        for (int i = 0; i < foregroundSpritesPerSide; ++i) {

            const Rectangle& source =
                rightForegroundSources[i % rightSourceCount];

            const float width =
                source.width * foregroundScale;

            const float height =
                source.height * foregroundScale;

            rightNextY -= height;

            const Rectangle destination = {
                static_cast<float>(m_windowWidth) - width + 24.0f,
                rightNextY,
                width,
                height
            };

            requireSuccessfulOperation(
                m_rightForegroundLayer.addSprite(
                    m_blocks,
                    source,
                    destination
                ),
                "Failed to add right foreground sprite."
            );

            rightNextY -= foregroundSpacing;
        }


        // ========================================================
        // INITIALIZE FOREGROUND COLLISIONS
        // ========================================================

        // Keep one Box2D sensor for every sprite in each foreground layer.
        // The vectors follow the stable sprite insertion order.
        createForegroundPhysicsBodies(
            m_leftForegroundLayer,
            m_leftForegroundPhysicsBodies
        );

        createForegroundPhysicsBodies(
            m_rightForegroundLayer,
            m_rightForegroundPhysicsBodies
        );


        // ========================================================
        // INITIALIZE RUSHER
        // ========================================================

        // Spawn the first Rusher immediately.
        spawnRusher();


        // ========================================================
        // DEBUG INFORMATION
        // ========================================================

        std::cout << "Central obstacles: "
            << m_obstacleLayer.getSpriteCount()
            << std::endl;

        std::cout << "Left foreground sprites: "
            << m_leftForegroundLayer.getSpriteCount()
            << std::endl;

        std::cout << "Right foreground sprites: "
            << m_rightForegroundLayer.getSpriteCount()
            << std::endl;

        std::cout << "Total foreground sprites: "
            << m_leftForegroundLayer.getSpriteCount() +
            m_rightForegroundLayer.getSpriteCount()
            << std::endl;

        std::cout << "Loner initialized at: "
            << m_loner.getCenterX()
            << ", "
            << m_loner.getCenterY()
            << std::endl;
    }


    // ============================================================
    // UPDATE - WITHOUT INPUT
    // ============================================================

    void ShooterLevel::update(float deltaTime) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // --------------------------------------------------------
        // Update scenery
        // --------------------------------------------------------

        m_leftWallLayer.update(deltaTime);
        m_rightWallLayer.update(deltaTime);

        m_obstacleLayer.update(deltaTime);

        m_leftForegroundLayer.update(deltaTime);
        m_rightForegroundLayer.update(deltaTime);

        // --------------------------------------------------------
        // Update player projectiles
        // --------------------------------------------------------

        updateProjectiles(deltaTime);

        // --------------------------------------------------------
        // Update Loner
        // --------------------------------------------------------

        if (m_lonerAlive) {
            m_loner.update(deltaTime);
        }

        // --------------------------------------------------------
        // Update Rushers
        // --------------------------------------------------------

        updateRushers(deltaTime);

        // --------------------------------------------------------
        // Update existing enemy projectiles
        // --------------------------------------------------------

        updateEnemyProjectiles(deltaTime);

        // --------------------------------------------------------
        // Create enemy projectile when ready
        // --------------------------------------------------------

        if (m_lonerAlive && m_loner.consumeFireRequest()) {
            fireEnemyProjectile();
        }

        // --------------------------------------------------------
        // Synchronize sensors and advance the fixed-step simulation
        // --------------------------------------------------------

        updateExplosions(deltaTime);
        updatePhysicsBodies();
        m_physicsWorld.step(deltaTime);
        processCollisionEvents();
    }


    // ============================================================
    // UPDATE - WITH INPUT
    // ============================================================

    void ShooterLevel::update(
        float deltaTime,
        const SDLGameEngine::InputState& input
    ) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // Update player movement first.
        m_player.update(deltaTime, input);

        // Update scenery, enemies and existing projectiles.
        update(deltaTime);

        // --------------------------------------------------------
        // Continuous player firing
        // --------------------------------------------------------

        if (input.fire) {

            m_fireTimer -= deltaTime;

            // Fire immediately and then repeat at fixed intervals.
            while (m_fireTimer <= 0.0f) {

                fireProjectile();

                m_fireTimer += fireInterval;
            }
        }
        else {

            // The next press should fire immediately.
            m_fireTimer = 0.0f;
        }
    }


    // ============================================================
    // CREATE PLAYER PROJECTILE
    // ============================================================

    void ShooterLevel::fireProjectile() {

        const float projectileX =
            m_player.getCenterX() - Projectile::width * 0.5f;

        const float projectileY =
            m_player.getTopY() - Projectile::height;

        auto projectile = std::make_unique<Projectile>(
            m_projectileTexture,
            projectileX,
            projectileY
        );

        const SDLGameEngine::PhysicsBodyId physicsBody =
            m_physicsWorld.createBox(
                projectile->getCenterX(),
                projectile->getCenterY(),
                Projectile::width,
                Projectile::height
            );

        m_projectilePhysicsBodies.emplace(
            projectile.get(),
            physicsBody
        );

        m_projectiles.push_back(std::move(projectile));
    }


    // ============================================================
    // UPDATE PLAYER PROJECTILES
    // ============================================================

    void ShooterLevel::updateProjectiles(float deltaTime) {

        for (auto iterator = m_projectiles.begin();
            iterator != m_projectiles.end();) {

            (*iterator)->update(deltaTime);

            if ((*iterator)->isOffScreen(
                static_cast<float>(m_windowHeight))) {

                const auto bodyIterator =
                    m_projectilePhysicsBodies.find(iterator->get());

                if (bodyIterator != m_projectilePhysicsBodies.end()) {
                    m_physicsWorld.destroyBody(bodyIterator->second);
                    m_projectilePhysicsBodies.erase(bodyIterator);
                }

                iterator = m_projectiles.erase(iterator);
            }
            else {
                ++iterator;
            }
        }
    }


    // ============================================================
    // CREATE ENEMY PROJECTILE
    // ============================================================

    void ShooterLevel::fireEnemyProjectile() {

        // The projectile starts at the centre of the Loner
        // and targets the player's current centre position.

        auto projectile = std::make_unique<EnemyProjectile>(
            m_enemyProjectileTexture,
            m_loner.getCenterX(),
            m_loner.getCenterY(),
            m_player.getCenterX(),
            m_player.getCenterY()
        );

        const SDLGameEngine::PhysicsBodyId physicsBody =
            m_physicsWorld.createBox(
                projectile->getCenterX(),
                projectile->getCenterY(),
                EnemyProjectile::width,
                EnemyProjectile::height
            );

        m_enemyProjectilePhysicsBodies.emplace(
            projectile.get(),
            physicsBody
        );

        m_enemyProjectiles.push_back(std::move(projectile));
    }


    // ============================================================
    // UPDATE ENEMY PROJECTILES
    // ============================================================

    void ShooterLevel::updateEnemyProjectiles(float deltaTime) {

        for (auto iterator = m_enemyProjectiles.begin();
            iterator != m_enemyProjectiles.end();) {

            (*iterator)->update(deltaTime);

            if ((*iterator)->isOffScreen(
                static_cast<float>(m_windowWidth),
                static_cast<float>(m_windowHeight))) {

                const auto bodyIterator =
                    m_enemyProjectilePhysicsBodies.find(iterator->get());

                if (bodyIterator != m_enemyProjectilePhysicsBodies.end()) {
                    m_physicsWorld.destroyBody(bodyIterator->second);
                    m_enemyProjectilePhysicsBodies.erase(bodyIterator);
                }

                iterator = m_enemyProjectiles.erase(iterator);
            }
            else {
                ++iterator;
            }
        }
    }


    // ============================================================
    // CREATE RUSHER
    // ============================================================

    void ShooterLevel::spawnRusher() {

        const float spawnX = getRandomRusherX(m_windowWidth);

        auto rusher = std::make_unique<Rusher>(
            m_rusherTexture,
            spawnX,
            rusherInitialY
        );

        const SDLGameEngine::PhysicsBodyId physicsBody =
            m_physicsWorld.createBox(
                rusher->getCenterX(),
                rusher->getCenterY(),
                64.0f,
                32.0f
            );

        m_rusherPhysicsBodies.emplace(
            rusher.get(),
            physicsBody
        );

        m_rushers.push_back(std::move(rusher));
    }


    // ============================================================
    // UPDATE RUSHERS
    // ============================================================

    void ShooterLevel::updateRushers(float deltaTime) {

        // Update all active Rushers.
        for (auto iterator = m_rushers.begin();
            iterator != m_rushers.end();) {

            (*iterator)->update(deltaTime);

            // Remove Rushers that have completely left the screen.
            if ((*iterator)->isOffScreen(
                static_cast<float>(m_windowHeight))) {

                const auto bodyIterator =
                    m_rusherPhysicsBodies.find(iterator->get());

                if (bodyIterator != m_rusherPhysicsBodies.end()) {
                    m_physicsWorld.destroyBody(bodyIterator->second);
                    m_rusherPhysicsBodies.erase(bodyIterator);
                }

                iterator = m_rushers.erase(iterator);
            }
            else {
                ++iterator;
            }
        }

        // Spawn new Rushers at fixed intervals.
        m_rusherSpawnTimer += deltaTime;

        while (m_rusherSpawnTimer >= rusherSpawnInterval) {

            m_rusherSpawnTimer -= rusherSpawnInterval;

            spawnRusher();
        }
    }


    // ============================================================
    // UPDATE PHYSICS BODY POSITIONS
    // ============================================================

    void ShooterLevel::updatePhysicsBodies() {

        // Persistent actors.
        m_physicsWorld.setPosition(
            m_playerPhysicsBody,
            m_player.getCenterX(),
            m_player.getCenterY()
        );

        if (m_lonerAlive) {
            m_physicsWorld.setPosition(
                m_lonerPhysicsBody,
                m_loner.getCenterX(),
                m_loner.getCenterY()
            );
        }

        // Player projectiles.
        for (const auto& projectile : m_projectiles) {

            const auto bodyIterator =
                m_projectilePhysicsBodies.find(projectile.get());

            if (bodyIterator != m_projectilePhysicsBodies.end()) {
                m_physicsWorld.setPosition(
                    bodyIterator->second,
                    projectile->getCenterX(),
                    projectile->getCenterY()
                );
            }
        }

        // Enemy projectiles.
        for (const auto& projectile : m_enemyProjectiles) {

            const auto bodyIterator =
                m_enemyProjectilePhysicsBodies.find(projectile.get());

            if (bodyIterator != m_enemyProjectilePhysicsBodies.end()) {
                m_physicsWorld.setPosition(
                    bodyIterator->second,
                    projectile->getCenterX(),
                    projectile->getCenterY()
                );
            }
        }

        // Rushers.
        for (const auto& rusher : m_rushers) {

            const auto bodyIterator =
                m_rusherPhysicsBodies.find(rusher.get());

            if (bodyIterator != m_rusherPhysicsBodies.end()) {
                m_physicsWorld.setPosition(
                    bodyIterator->second,
                    rusher->getCenterX(),
                    rusher->getCenterY()
                );
            }
        }

        // Scrolling scenery changes its position and may recycle sprites.
        // Keep the associated Box2D sensors aligned with those rectangles.
        updateForegroundPhysicsBodies(
            m_leftForegroundLayer,
            m_leftForegroundPhysicsBodies
        );

        updateForegroundPhysicsBodies(
            m_rightForegroundLayer,
            m_rightForegroundPhysicsBodies
        );
    }



    // ============================================================
    // FOREGROUND PHYSICS BODIES
    // ============================================================

    void ShooterLevel::createForegroundPhysicsBodies(
        const SDLGameEngine::ScrollingLayer& layer,
        std::vector<SDLGameEngine::PhysicsBodyId>& bodies
    ) {

        const std::vector<Rectangle> destinations =
            layer.getSpriteDestinations();

        bodies.reserve(destinations.size());

        for (const Rectangle& destination : destinations) {

            const SDLGameEngine::PhysicsBodyId body =
                m_physicsWorld.createBox(
                    destination.x + destination.width * 0.5f,
                    destination.y + destination.height * 0.5f,
                    destination.width,
                    destination.height
                );

            bodies.push_back(body);
        }
    }


    void ShooterLevel::updateForegroundPhysicsBodies(
        const SDLGameEngine::ScrollingLayer& layer,
        const std::vector<SDLGameEngine::PhysicsBodyId>& bodies
    ) {

        const std::vector<Rectangle> destinations =
            layer.getSpriteDestinations();

        const std::size_t count =
            std::min(destinations.size(), bodies.size());

        for (std::size_t i = 0; i < count; ++i) {

            const Rectangle& destination = destinations[i];

            m_physicsWorld.setPosition(
                bodies[i],
                destination.x + destination.width * 0.5f,
                destination.y + destination.height * 0.5f
            );
        }
    }


    bool ShooterLevel::resolveForegroundCollision(
        SDLGameEngine::PhysicsBodyId body
    ) {

        constexpr float shipWidth = 64.0f;
        constexpr float shipHeight = 64.0f;
        constexpr float separation = 1.0f;

        // Find the sprite index represented by this Box2D body.
        const auto resolveInLayer = [this, body](
            const SDLGameEngine::ScrollingLayer& layer,
            const std::vector<SDLGameEngine::PhysicsBodyId>& bodies
            ) -> bool {

                const auto bodyIterator = std::find_if(
                    bodies.begin(),
                    bodies.end(),
                    [body](SDLGameEngine::PhysicsBodyId candidate) {
                        return candidate.value == body.value;
                    }
                );

                if (bodyIterator == bodies.end()) {
                    return false;
                }

                const std::size_t spriteIndex =
                    static_cast<std::size_t>(
                        std::distance(bodies.begin(), bodyIterator)
                        );

                const std::vector<Rectangle> destinations =
                    layer.getSpriteDestinations();

                if (spriteIndex >= destinations.size()) {
                    return false;
                }

                const Rectangle& obstacle = destinations[spriteIndex];

                const float playerX = m_player.getX();
                const float playerY = m_player.getY();

                const float overlapX =
                    std::min(playerX + shipWidth, obstacle.x + obstacle.width) -
                    std::max(playerX, obstacle.x);

                const float overlapY =
                    std::min(playerY + shipHeight, obstacle.y + obstacle.height) -
                    std::max(playerY, obstacle.y);

                if (overlapX <= 0.0f || overlapY <= 0.0f) {
                    return false;
                }

                float correctedX = playerX;
                float correctedY = playerY;

                // Correct the axis with the smallest overlap. This allows the
                // player to move along the obstacle instead of being destroyed.
                if (overlapX < overlapY) {

                    const float playerCenterX = playerX + shipWidth * 0.5f;
                    const float obstacleCenterX =
                        obstacle.x + obstacle.width * 0.5f;

                    if (playerCenterX < obstacleCenterX) {
                        correctedX = obstacle.x - shipWidth - separation;
                    }
                    else {
                        correctedX = obstacle.x + obstacle.width + separation;
                    }
                }
                else {

                    const float playerCenterY = playerY + shipHeight * 0.5f;
                    const float obstacleCenterY =
                        obstacle.y + obstacle.height * 0.5f;

                    if (playerCenterY < obstacleCenterY) {
                        correctedY = obstacle.y - shipHeight - separation;
                    }
                    else {
                        correctedY = obstacle.y + obstacle.height + separation;
                    }
                }

                m_player.setPosition(correctedX, correctedY);

                // Keep the player's Box2D sensor at its corrected position.
                m_physicsWorld.setPosition(
                    m_playerPhysicsBody,
                    m_player.getCenterX(),
                    m_player.getCenterY()
                );

                return true;
            };

        if (resolveInLayer(
            m_leftForegroundLayer,
            m_leftForegroundPhysicsBodies)) {
            return true;
        }

        return resolveInLayer(
            m_rightForegroundLayer,
            m_rightForegroundPhysicsBodies
        );
    }


    // ============================================================
    // BOX2D COLLISION EVENTS
    // ============================================================

    void ShooterLevel::processCollisionEvents() {

        const auto collisionEvents =
            m_physicsWorld.consumeCollisionEvents();

        const auto sameBody = [](
            SDLGameEngine::PhysicsBodyId first,
            SDLGameEngine::PhysicsBodyId second
            ) {
                return first.value == second.value;
            };

        // Find a game object by its Box2D body identifier.
        const auto findPlayerProjectile = [this](
            SDLGameEngine::PhysicsBodyId body
            ) -> const Projectile* {

                for (const auto& entry : m_projectilePhysicsBodies) {
                    if (entry.second.value == body.value) {
                        return entry.first;
                    }
                }

                return nullptr;
            };

        const auto findEnemyProjectile = [this](
            SDLGameEngine::PhysicsBodyId body
            ) -> const EnemyProjectile* {

                for (const auto& entry : m_enemyProjectilePhysicsBodies) {
                    if (entry.second.value == body.value) {
                        return entry.first;
                    }
                }

                return nullptr;
            };

        const auto findRusher = [this](
            SDLGameEngine::PhysicsBodyId body
            ) -> const Rusher* {

                for (const auto& entry : m_rusherPhysicsBodies) {
                    if (entry.second.value == body.value) {
                        return entry.first;
                    }
                }

                return nullptr;
            };

        for (const auto& collision : collisionEvents) {

            // ----------------------------------------------------
            // Player missile hits the Loner or a Rusher.
            // ----------------------------------------------------

            const Projectile* playerProjectile =
                findPlayerProjectile(collision.bodyA);

            SDLGameEngine::PhysicsBodyId otherBody = collision.bodyB;

            if (playerProjectile == nullptr) {
                playerProjectile = findPlayerProjectile(collision.bodyB);
                otherBody = collision.bodyA;
            }

            if (playerProjectile != nullptr) {

                if (m_lonerAlive &&
                    sameBody(otherBody, m_lonerPhysicsBody)) {

                    addExplosion(
                        m_loner.getCenterX(),
                        m_loner.getCenterY()
                    );

                    destroyPlayerProjectile(playerProjectile);
                    destroyLoner();
                    continue;
                }

                const Rusher* hitRusher = findRusher(otherBody);

                if (hitRusher != nullptr) {

                    addExplosion(
                        hitRusher->getCenterX(),
                        hitRusher->getCenterY()
                    );

                    destroyPlayerProjectile(playerProjectile);
                    destroyRusher(hitRusher);
                    continue;
                }
            }

            // ----------------------------------------------------
            // Enemy projectile hits the player's spaceship.
            // ----------------------------------------------------

            const EnemyProjectile* enemyProjectile =
                findEnemyProjectile(collision.bodyA);

            otherBody = collision.bodyB;

            if (enemyProjectile == nullptr) {
                enemyProjectile = findEnemyProjectile(collision.bodyB);
                otherBody = collision.bodyA;
            }

            if (enemyProjectile != nullptr &&
                sameBody(otherBody, m_playerPhysicsBody)) {

                // The projectile explodes at the point where it hits the ship.
                addExplosion(
                    enemyProjectile->getCenterX(),
                    enemyProjectile->getCenterY()
                );

                destroyEnemyProjectile(enemyProjectile);
                continue;
            }

            // ----------------------------------------------------
            // Player ship collides with foreground scenery.
            // Use the Box2D event to keep the ship outside the obstacle.
            // ----------------------------------------------------

            const bool playerTouchesForeground =
                sameBody(collision.bodyA, m_playerPhysicsBody) ||
                sameBody(collision.bodyB, m_playerPhysicsBody);

            if (playerTouchesForeground) {

                const SDLGameEngine::PhysicsBodyId foregroundBody =
                    sameBody(collision.bodyA, m_playerPhysicsBody)
                    ? collision.bodyB
                    : collision.bodyA;

                if (resolveForegroundCollision(foregroundBody)) {
                    continue;
                }
            }

            // ----------------------------------------------------
            // Direct contact between the player's ship and an enemy.
            // The enemy is removed and an explosion is shown at impact.
            // ----------------------------------------------------

            const bool playerIsA =
                sameBody(collision.bodyA, m_playerPhysicsBody);

            const bool playerIsB =
                sameBody(collision.bodyB, m_playerPhysicsBody);

            if (playerIsA || playerIsB) {

                otherBody = playerIsA
                    ? collision.bodyB
                    : collision.bodyA;

                if (m_lonerAlive &&
                    sameBody(otherBody, m_lonerPhysicsBody)) {

                    addExplosion(
                        m_loner.getCenterX(),
                        m_loner.getCenterY()
                    );

                    destroyLoner();
                    continue;
                }

                const Rusher* collidingRusher = findRusher(otherBody);

                if (collidingRusher != nullptr) {

                    addExplosion(
                        collidingRusher->getCenterX(),
                        collidingRusher->getCenterY()
                    );

                    destroyRusher(collidingRusher);
                }
            }
        }
    }


    // ============================================================
    // REMOVE OBJECTS AND THEIR BOX2D BODIES
    // ============================================================

    void ShooterLevel::destroyPlayerProjectile(
        const Projectile* projectile
    ) {

        const auto bodyIterator =
            m_projectilePhysicsBodies.find(projectile);

        if (bodyIterator != m_projectilePhysicsBodies.end()) {
            m_physicsWorld.destroyBody(bodyIterator->second);
            m_projectilePhysicsBodies.erase(bodyIterator);
        }

        m_projectiles.erase(
            std::remove_if(
                m_projectiles.begin(),
                m_projectiles.end(),
                [projectile](const std::unique_ptr<Projectile>& current) {
                    return current.get() == projectile;
                }
            ),
            m_projectiles.end()
        );
    }


    void ShooterLevel::destroyEnemyProjectile(
        const EnemyProjectile* projectile
    ) {

        const auto bodyIterator =
            m_enemyProjectilePhysicsBodies.find(projectile);

        if (bodyIterator != m_enemyProjectilePhysicsBodies.end()) {
            m_physicsWorld.destroyBody(bodyIterator->second);
            m_enemyProjectilePhysicsBodies.erase(bodyIterator);
        }

        m_enemyProjectiles.erase(
            std::remove_if(
                m_enemyProjectiles.begin(),
                m_enemyProjectiles.end(),
                [projectile](
                    const std::unique_ptr<EnemyProjectile>& current
                    ) {
                        return current.get() == projectile;
                }
            ),
            m_enemyProjectiles.end()
        );
    }


    void ShooterLevel::destroyRusher(const Rusher* rusher) {

        const auto bodyIterator = m_rusherPhysicsBodies.find(rusher);

        if (bodyIterator != m_rusherPhysicsBodies.end()) {
            m_physicsWorld.destroyBody(bodyIterator->second);
            m_rusherPhysicsBodies.erase(bodyIterator);
        }

        m_rushers.erase(
            std::remove_if(
                m_rushers.begin(),
                m_rushers.end(),
                [rusher](const std::unique_ptr<Rusher>& current) {
                    return current.get() == rusher;
                }
            ),
            m_rushers.end()
        );
    }


    void ShooterLevel::destroyLoner() {

        if (!m_lonerAlive) {
            return;
        }

        m_physicsWorld.destroyBody(m_lonerPhysicsBody);
        m_lonerPhysicsBody = {};
        m_lonerAlive = false;
    }


    // ============================================================
    // EXPLOSION EFFECTS
    // ============================================================

    void ShooterLevel::addExplosion(
        float centerX,
        float centerY
    ) {

        m_explosions.push_back({
            centerX,
            centerY,
            0.0f,
            0
            });
    }


    void ShooterLevel::updateExplosions(float deltaTime) {

        for (auto iterator = m_explosions.begin();
            iterator != m_explosions.end();) {

            iterator->animationTimer += deltaTime;

            while (iterator->animationTimer >= explosionFrameDuration &&
                iterator->currentFrame < explosionFrameCount) {

                iterator->animationTimer -= explosionFrameDuration;
                ++iterator->currentFrame;
            }

            if (iterator->currentFrame >= explosionFrameCount) {
                iterator = m_explosions.erase(iterator);
            }
            else {
                ++iterator;
            }
        }
    }


    void ShooterLevel::renderExplosions(Renderer& renderer) {

        for (const Explosion& explosion : m_explosions) {

            const int column =
                explosion.currentFrame % explosionFramesPerRow;

            const int row =
                explosion.currentFrame / explosionFramesPerRow;

            const Rectangle source = {
                static_cast<float>(column) * explosionSize,
                static_cast<float>(row) * explosionSize,
                explosionSize,
                explosionSize
            };

            const Rectangle destination = {
                explosion.centerX - explosionSize * 0.5f,
                explosion.centerY - explosionSize * 0.5f,
                explosionSize,
                explosionSize
            };

            renderer.drawTexture(
                m_explosionTexture,
                source,
                destination
            );
        }
    }



    // ============================================================
    // RENDER
    // ============================================================

    void ShooterLevel::render(Renderer& renderer) {

        // 1. Draw galaxy background.
        renderer.drawTexture(
            m_background,
            m_backgroundSource,
            m_backgroundDestination
        );

        // 2. Draw side walls.
        m_leftWallLayer.render(renderer);
        m_rightWallLayer.render(renderer);

        // 3. Draw central obstacles.
        m_obstacleLayer.render(renderer);

        // 4. Draw foreground scenery.
        m_leftForegroundLayer.render(renderer);
        m_rightForegroundLayer.render(renderer);

        // 5. Draw Loner.
        if (m_lonerAlive) {
            m_loner.render(renderer);
        }

        // 6. Draw Rushers.
        for (const auto& rusher : m_rushers) {
            rusher->render(renderer);
        }

        // 7. Draw player projectiles.
        for (const auto& projectile : m_projectiles) {
            projectile->render(renderer);
        }

        // 8. Draw enemy projectiles.
        for (const auto& projectile : m_enemyProjectiles) {
            projectile->render(renderer);
        }

        // 9. Draw player ship.
        m_player.render(renderer);

        // 10. Draw active explosions over the other sprites.
        renderExplosions(renderer);
    }

} // namespace Shooter