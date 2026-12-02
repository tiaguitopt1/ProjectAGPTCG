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

    // deltaTime is measured in seconds.
    using UpdateCallback = std::function<void(float deltaTime)>;

    using RenderCallback = std::function<void(Renderer&)>;

    class Engine {
    public:
        Engine();

        explicit Engine(const EngineConfig& config);

        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;

        bool initialize(const EngineConfig& config = {});

        void run(std::unique_ptr<Level> level);

        // Kept for compatibility with existing games.
        void run(RenderCallback renderCallback = {});

        void run(
            UpdateCallback updateCallback,
            RenderCallback renderCallback
        );

        void shutdown();

        bool isRunning() const;

        ResourceManager& getResourceManager();

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}