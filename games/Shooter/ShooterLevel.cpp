#include "ShooterLevel.h"

#include "SDLGameEngine/Texture.h"

#include <iostream>
#include <stdexcept>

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

}

namespace Shooter {

    using SDLGameEngine::Rectangle;
    using SDLGameEngine::Renderer;
    using SDLGameEngine::Texture;


    ShooterLevel::ShooterLevel(
        const Texture& background,
        const Texture& blocks,
        const Texture& playerTexture,
        int windowWidth,
        int windowHeight
    )
        : m_background(background),
        m_blocks(blocks),
        m_windowWidth(windowWidth),
        m_player(playerTexture, windowWidth, windowHeight),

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
        // DEBUG INFORMATION
        // ========================================================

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

        std::cout << "Foreground speed: "
            << foregroundSpeed
            << " pixels per second."
            << std::endl;
    }


    // ============================================================
    // UPDATE - WITHOUT INPUT
    // ============================================================

    void ShooterLevel::update(float deltaTime) {

        m_leftWallLayer.update(deltaTime);
        m_rightWallLayer.update(deltaTime);

        m_obstacleLayer.update(deltaTime);

        m_leftForegroundLayer.update(deltaTime);
        m_rightForegroundLayer.update(deltaTime);
    }


    // ============================================================
    // UPDATE - WITH INPUT
    // ============================================================

    void ShooterLevel::update(
        float deltaTime,
        const SDLGameEngine::InputState& input
    ) {

        // Update the existing scrolling scenery.
        update(deltaTime);

        // Update the player ship.
        m_player.update(deltaTime, input);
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

        // 5. Draw player ship on top of the scenery.
        m_player.render(renderer);
    }

} // namespace Shooter