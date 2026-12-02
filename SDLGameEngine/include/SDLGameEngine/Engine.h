
#pragma once

#include <memory>
#include <string>
#include <functional>

#include "SDLGameEngine/Renderer.h"

namespace SDLGameEngine {

    class ResourceManager;
    class Level;

    struct EngineConfig {
        std::string title = "SDLGameEngine";
        int width = 800;
        int height = 600;
        float bgColor[4] = { 0.2f, 0.3f, 0.3f, 1.0f };
    };

    // Updates the game's state.
    // deltaTime is measured in seconds.
    using UpdateCallback = std::function<void(float deltaTime)>;

    // Draws the game's current state.
    using RenderCallback = std::function<void(Renderer&)>;

    class Engine {
    public:
        Engine();

        // Construct and initialize the engine using a configuration.
        explicit Engine(const EngineConfig& config);

        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;

        bool initialize(const EngineConfig& config = {});

        // Run a complete level.
        void run(std::unique_ptr<Level> level);

        // Run with rendering only.
        // Kept for compatibility with existing games.
        void run(RenderCallback renderCallback = {});

        // Run with separate update and rendering callbacks.
        void run(
            UpdateCallback updateCallback,
            RenderCallback renderCallback
        );

        void shutdown();

        bool isRunning() const;

        // Access the engine's resource manager.
        ResourceManager& getResourceManager();

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

} // namespace SDLGameEngine
