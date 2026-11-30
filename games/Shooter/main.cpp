
#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Texture.h"
#include "SDLGameEngine/ScrollingLayer.h"

#include <iostream>

int main()
{
    SDLGameEngine::Engine engine;


    // --------------------------------------------------------
    // Configure the game window
    // --------------------------------------------------------

    SDLGameEngine::EngineConfig config;

    config.title = "Shooter - Xenon 2000";
    config.width = 800;
    config.height = 600;

    config.bgColor[0] = 0.05f;
    config.bgColor[1] = 0.05f;
    config.bgColor[2] = 0.1f;
    config.bgColor[3] = 1.0f;


    // --------------------------------------------------------
    // Initialize engine
    // --------------------------------------------------------

    if (!engine.initialize(config))
    {
        std::cerr << "Failed to initialize Shooter engine."
            << std::endl;

        return -1;
    }


    // --------------------------------------------------------
    // Load background
    // --------------------------------------------------------

    SDLGameEngine::Texture* background =
        engine.getResourceManager().loadTexture("galaxy2.bmp");

    if (background == nullptr)
    {
        std::cerr << "Failed to load galaxy2.bmp!"
            << std::endl;

        engine.shutdown();
        return -1;
    }


    // --------------------------------------------------------
    // Load Blocks texture atlas
    // --------------------------------------------------------

    SDLGameEngine::Texture* blocks =
        engine.getResourceManager().loadTexture("Blocks.bmp");

    if (blocks == nullptr)
    {
        std::cerr << "Failed to load Blocks.bmp!"
            << std::endl;

        engine.shutdown();
        return -1;
    }


    std::cout << "Blocks atlas loaded: "
        << blocks->getWidth()
        << " x "
        << blocks->getHeight()
        << std::endl;


    // --------------------------------------------------------
    // Background source and destination
    // --------------------------------------------------------

    const SDLGameEngine::Rectangle backgroundSource = {
        0.0f,
        0.0f,
        static_cast<float>(background->getWidth()),
        static_cast<float>(background->getHeight())
    };

    const SDLGameEngine::Rectangle backgroundDestination = {
        0.0f,
        0.0f,
        static_cast<float>(config.width),
        static_cast<float>(config.height)
    };


    // ========================================================
    // SIDE SCENERY - TEXTURE SELECTION
    // ========================================================

    const SDLGameEngine::Rectangle left1Source = {
        0.0f, 544.0f, 160.0f, 64.0f
    };

    const SDLGameEngine::Rectangle left2Source = {
        94.0f, 1344.0f, 192.0f, 192.0f
    };

    const SDLGameEngine::Rectangle left3Source = {
        0.0f, 480.0f, 160.0f, 64.0f
    };

    const SDLGameEngine::Rectangle right1Source = {
        64.0f, 1472.0f, 160.0f, 64.0f
    };

    const SDLGameEngine::Rectangle right2Source = {
        192.0f, 480.0f, 160.0f, 64.0f
    };


    // ========================================================
    // WALL MOVEMENT SETTINGS
    // ========================================================

    constexpr float wallSpeed = 80.0f;

    constexpr float shortGapSeconds = 2.0f;

    const float shortGapHeight =
        wallSpeed * shortGapSeconds;

    constexpr float longGapSeconds = 6.0f;

    const float longGapHeight =
        wallSpeed * longGapSeconds;


    SDLGameEngine::ScrollingLayer leftWallLayer(
        static_cast<float>(config.height),
        wallSpeed,
        0.0f
    );

    SDLGameEngine::ScrollingLayer rightWallLayer(
        static_cast<float>(config.height),
        wallSpeed,
        0.0f
    );


    // ========================================================
    // LEFT WALL - MIXED FORMATION SEQUENCE
    // ========================================================

    if (!leftWallLayer.addSprite(
        *blocks,
        left3Source,
        { 0.0f, -128.0f, 160.0f, 64.0f }
    ) ||

        !leftWallLayer.addSprite(
            *blocks,
            left3Source,
            { 0.0f, -64.0f, 160.0f, 64.0f }
        ))
    {
        std::cerr << "Failed to add Left 3 formation."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!leftWallLayer.addSpacer(0.0f, shortGapHeight))
    {
        std::cerr << "Failed to add left wall spacer."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!leftWallLayer.addSprite(
        *blocks,
        left1Source,
        { 0.0f, 160.0f, 160.0f, 64.0f }
    ))
    {
        std::cerr << "Failed to add Left 1 formation."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!leftWallLayer.addSpacer(224.0f, shortGapHeight))
    {
        std::cerr << "Failed to add left wall spacer."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!leftWallLayer.addSprite(
        *blocks,
        left2Source,
        { 0.0f, 384.0f, 192.0f, 192.0f }
    ))
    {
        std::cerr << "Failed to add Left 2 formation."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!leftWallLayer.addSpacer(576.0f, longGapHeight))
    {
        std::cerr << "Failed to add left wall long spacer."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    // ========================================================
    // RIGHT WALL - MIXED FORMATION SEQUENCE
    // ========================================================

    if (!rightWallLayer.addSprite(
        *blocks,
        right2Source,
        { 640.0f, -128.0f, 160.0f, 64.0f }
    ) ||

        !rightWallLayer.addSprite(
            *blocks,
            right2Source,
            { 640.0f, -64.0f, 160.0f, 64.0f }
        ))
    {
        std::cerr << "Failed to add Right 2 formation."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!rightWallLayer.addSpacer(0.0f, shortGapHeight))
    {
        std::cerr << "Failed to add right wall spacer."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!rightWallLayer.addSprite(
        *blocks,
        right1Source,
        { 640.0f, 160.0f, 160.0f, 64.0f }
    ))
    {
        std::cerr << "Failed to add Right 1 formation."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!rightWallLayer.addSpacer(224.0f, shortGapHeight))
    {
        std::cerr << "Failed to add right wall spacer."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!rightWallLayer.addSprite(
        *blocks,
        right1Source,
        { 640.0f, 384.0f, 160.0f, 64.0f }
    ) ||

        !rightWallLayer.addSprite(
            *blocks,
            right2Source,
            { 640.0f, 448.0f, 160.0f, 64.0f }
        ) ||

        !rightWallLayer.addSprite(
            *blocks,
            right1Source,
            { 640.0f, 512.0f, 160.0f, 64.0f }
        ))
    {
        std::cerr << "Failed to add right wall mixed formation."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    if (!rightWallLayer.addSpacer(576.0f, longGapHeight))
    {
        std::cerr << "Failed to add right wall long spacer."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    // ========================================================
    // CENTRAL OBSTACLES - TEXTURE SELECTION
    // ========================================================

    const SDLGameEngine::Rectangle center1Source = {
        0.0f, 1472.0f, 64.0f, 64.0f
    };

    const SDLGameEngine::Rectangle center2Source = {
        64.0f, 1344.0f, 32.0f, 64.0f
    };

    const SDLGameEngine::Rectangle center3Source = {
        256.0f, 1504.0f, 32.0f, 32.0f
    };


    // ========================================================
    // CENTRAL OBSTACLES - SIX SPRITES
    // ========================================================

    constexpr float obstacleSpeed = 80.0f;
    constexpr float obstacleSpacing = 260.0f;

    SDLGameEngine::ScrollingLayer obstacleLayer(
        static_cast<float>(config.height),
        obstacleSpeed,
        obstacleSpacing
    );


    // First group

    const SDLGameEngine::Rectangle center1Destination = {
        240.0f, -120.0f, 96.0f, 96.0f
    };

    const SDLGameEngine::Rectangle center2Destination = {
        470.0f, -508.0f, 64.0f, 128.0f
    };

    const SDLGameEngine::Rectangle center3Destination = {
        360.0f, -832.0f, 64.0f, 64.0f
    };


    // Second group

    const SDLGameEngine::Rectangle center1Destination2 = {
        410.0f, -1188.0f, 96.0f, 96.0f
    };

    const SDLGameEngine::Rectangle center2Destination2 = {
        250.0f, -1576.0f, 64.0f, 128.0f
    };

    const SDLGameEngine::Rectangle center3Destination2 = {
        500.0f, -1900.0f, 64.0f, 64.0f
    };


    if (!obstacleLayer.addSprite(
        *blocks,
        center1Source,
        center1Destination
    ) ||

        !obstacleLayer.addSprite(
            *blocks,
            center2Source,
            center2Destination
        ) ||

        !obstacleLayer.addSprite(
            *blocks,
            center3Source,
            center3Destination
        ) ||

        !obstacleLayer.addSprite(
            *blocks,
            center1Source,
            center1Destination2
        ) ||

        !obstacleLayer.addSprite(
            *blocks,
            center2Source,
            center2Destination2
        ) ||

        !obstacleLayer.addSprite(
            *blocks,
            center3Source,
            center3Destination2
        ))
    {
        std::cerr << "Failed to add central obstacles."
            << std::endl;

        engine.shutdown();
        return -1;
    }


    std::cout << "Central obstacles: "
        << obstacleLayer.getSpriteCount()
        << std::endl;


    // ========================================================
    // FOREGROUND - TEXTURE SELECTION
    // ========================================================

    // LEFT 1

    const SDLGameEngine::Rectangle foregroundL1Source = {
        64.0f, 800.0f, 96.0f, 224.0f
    };

    // LEFT 2

    const SDLGameEngine::Rectangle foregroundL2Source = {
        0.0f, 96.0f, 224.0f, 192.0f
    };

    // LEFT 3

    const SDLGameEngine::Rectangle foregroundL3Source = {
        224.0f, 96.0f, 32.0f, 64.0f
    };

    // LEFT 4

    const SDLGameEngine::Rectangle foregroundL4Source = {
        416.0f, 1280.0f, 64.0f, 192.0f
    };

    // LEFT 5

    const SDLGameEngine::Rectangle foregroundL5Source = {
        0.0f, 672.0f, 192.0f, 64.0f
    };

    // LEFT 6

    const SDLGameEngine::Rectangle foregroundL6Source = {
        160.0f, 608.0f, 192.0f, 64.0f
    };


    // RIGHT 1

    const SDLGameEngine::Rectangle foregroundR1Source = {
        320.0f, 320.0f, 128.0f, 64.0f
    };

    // RIGHT 2

    const SDLGameEngine::Rectangle foregroundR2Source = {
        352.0f, 384.0f, 96.0f, 96.0f
    };

    // RIGHT 3

    const SDLGameEngine::Rectangle foregroundR3Source = {
        128.0f, 384.0f, 128.0f, 96.0f
    };

    // RIGHT 4

    const SDLGameEngine::Rectangle foregroundR4Source = {
        0.0f, 800.0f, 96.0f, 224.0f
    };


    // ========================================================
    // FOREGROUND - PARALLAX SETTINGS
    // ========================================================

    constexpr float foregroundSpeed = 120.0f;

    // Smaller spacing means more foreground rocks can be
    // visible at the same time.

    constexpr float foregroundSpacing = 40.0f;

    constexpr float foregroundScale = 1.25f;

    constexpr int foregroundSpritesPerSide = 20;


    // Two independent foreground layers.
    // This lets the left and right sides recycle independently.

    SDLGameEngine::ScrollingLayer leftForegroundLayer(
        static_cast<float>(config.height),
        foregroundSpeed,
        foregroundSpacing
    );

    SDLGameEngine::ScrollingLayer rightForegroundLayer(
        static_cast<float>(config.height),
        foregroundSpeed,
        foregroundSpacing
    );


    // --------------------------------------------------------
    // Foreground source arrays
    // --------------------------------------------------------

    // The left side uses six different formations.

    const SDLGameEngine::Rectangle leftForegroundSources[] = {
        foregroundL1Source,
        foregroundL5Source,
        foregroundL2Source,
        foregroundL6Source,
        foregroundL4Source,
        foregroundL3Source
    };


    // The right side uses four different formations.

    const SDLGameEngine::Rectangle rightForegroundSources[] = {
        foregroundR4Source,
        foregroundR1Source,
        foregroundR2Source,
        foregroundR3Source
    };


    constexpr int leftSourceCount = 6;
    constexpr int rightSourceCount = 4;


    // --------------------------------------------------------
    // Build left foreground layer
    // --------------------------------------------------------

    // Every sprite starts above the window.
    //
    // Each new sprite is placed above the previous one.
    // Its position is calculated using its actual scaled height.
    //
    // Twenty sprites are distributed over the scrolling sequence.

    float leftNextY = 0.0f;

    for (int i = 0; i < foregroundSpritesPerSide; ++i)
    {
        const SDLGameEngine::Rectangle& source =
            leftForegroundSources[i % leftSourceCount];


        const float width =
            source.width * foregroundScale;

        const float height =
            source.height * foregroundScale;


        leftNextY -= height;


        const SDLGameEngine::Rectangle destination = {
            -24.0f,
            leftNextY,
            width,
            height
        };


        if (!leftForegroundLayer.addSprite(
            *blocks,
            source,
            destination
        ))
        {
            std::cerr << "Failed to add left foreground sprite "
                << i << "."
                << std::endl;

            engine.shutdown();
            return -1;
        }


        // Leave the configured gap before the next sprite.

        leftNextY -= foregroundSpacing;
    }


    // --------------------------------------------------------
    // Build right foreground layer
    // --------------------------------------------------------

    float rightNextY = 0.0f;

    for (int i = 0; i < foregroundSpritesPerSide; ++i)
    {
        const SDLGameEngine::Rectangle& source =
            rightForegroundSources[i % rightSourceCount];


        const float width =
            source.width * foregroundScale;

        const float height =
            source.height * foregroundScale;


        rightNextY -= height;


        const SDLGameEngine::Rectangle destination = {
            static_cast<float>(config.width) - width + 24.0f,
            rightNextY,
            width,
            height
        };


        if (!rightForegroundLayer.addSprite(
            *blocks,
            source,
            destination
        ))
        {
            std::cerr << "Failed to add right foreground sprite "
                << i << "."
                << std::endl;

            engine.shutdown();
            return -1;
        }


        rightNextY -= foregroundSpacing;
    }


    std::cout << "Left foreground sprites: "
        << leftForegroundLayer.getSpriteCount()
        << std::endl;

    std::cout << "Right foreground sprites: "
        << rightForegroundLayer.getSpriteCount()
        << std::endl;

    std::cout << "Total foreground sprites: "
        << leftForegroundLayer.getSpriteCount() +
        rightForegroundLayer.getSpriteCount()
        << std::endl;

    std::cout << "Foreground speed: "
        << foregroundSpeed
        << " pixels per second."
        << std::endl;


    // ========================================================
    // MAIN GAME LOOP
    // ========================================================

    engine.run(

        // ====================================================
        // UPDATE CALLBACK
        // ====================================================

        [
            &leftWallLayer,
            &rightWallLayer,
            &obstacleLayer,
            &leftForegroundLayer,
            &rightForegroundLayer
        ](float deltaTime)
        {
            // Update side walls.

            leftWallLayer.update(deltaTime);
            rightWallLayer.update(deltaTime);


            // Update central obstacles.

            obstacleLayer.update(deltaTime);


            // Update left and right foreground independently.

            leftForegroundLayer.update(deltaTime);
            rightForegroundLayer.update(deltaTime);
        },


        // ====================================================
        // RENDER CALLBACK
        // ====================================================

        [
            background,
            backgroundSource,
            backgroundDestination,
            &leftWallLayer,
            &rightWallLayer,
            &obstacleLayer,
            &leftForegroundLayer,
            &rightForegroundLayer
        ](SDLGameEngine::Renderer& renderer)
        {
            // 1. Draw galaxy background.

            renderer.drawTexture(
                *background,
                backgroundSource,
                backgroundDestination
            );


            // 2. Draw side walls.

            leftWallLayer.render(renderer);
            rightWallLayer.render(renderer);


            // 3. Draw central obstacles.

            obstacleLayer.render(renderer);


            // 4. Draw foreground scenery last.

            leftForegroundLayer.render(renderer);
            rightForegroundLayer.render(renderer);
        }
    );


    return 0;
}
