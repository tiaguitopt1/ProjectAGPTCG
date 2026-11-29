#pragma once

#include <memory>
#include <string>
#include <functional>

#include "SDLGameEngine/Renderer.h"

namespace SDLGameEngine {

    class ResourceManager;

    struct EngineConfig {
        std::string title = "SDLGameEngine";
        int width = 800;
        int height = 600;
        float bgColor[4] = { 0.2f, 0.3f, 0.3f, 1.0f };
    };

    using RenderCallback = std::function<void(Renderer&)>;

    class Engine {
    public:
        Engine();
        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;

        bool initialize(const EngineConfig& config = {});

        void run(RenderCallback renderCallback = {});

        void shutdown();

        bool isRunning() const;

        // Access the engine's resource manager.
        ResourceManager& getResourceManager();

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

} // namespace SDLGameEngine