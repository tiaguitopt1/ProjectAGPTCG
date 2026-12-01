#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Level.h"
#include "SDLGameEngine/InputState.h"

#include "Platform/Platform.h"
#include "Renderer/OpenGLRenderer.h"
#include "Input/InputManager.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <functional>
#include <memory>
#include <utility>
#include <stdexcept>

namespace SDLGameEngine {

    class Engine::Impl {
    public:

        Impl() = default;

        ~Impl() {
            shutdown();
        }

        // --------------------------------------------------------
        // Initialize engine
        // --------------------------------------------------------

        bool initialize(const EngineConfig& config) {

            // Prevent accidental double initialization.
            if (m_sdlInitialized || m_window || m_context || m_renderer) {
                SDL_Log("Engine is already initialized.");
                return false;
            }

            m_config = config;

            // ----------------------------------------------------
            // Initialize SDL3 and Gamepad subsystem
            // ----------------------------------------------------

            if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
                SDL_Log("SDL_Init failed: %s", SDL_GetError());

                SDL_Quit();

                return false;
            }

            m_sdlInitialized = true;

            // ----------------------------------------------------
            // Initialize InputManager
            // ----------------------------------------------------

            m_inputManager.initialize();

            // ----------------------------------------------------
            // Configure OpenGL 3.3 Core
            // ----------------------------------------------------

            if (!SDL_GL_SetAttribute(
                SDL_GL_CONTEXT_PROFILE_MASK,
                SDL_GL_CONTEXT_PROFILE_CORE) ||

                !SDL_GL_SetAttribute(
                    SDL_GL_CONTEXT_MAJOR_VERSION,
                    3) ||

                !SDL_GL_SetAttribute(
                    SDL_GL_CONTEXT_MINOR_VERSION,
                    3) ||

                !SDL_GL_SetAttribute(
                    SDL_GL_STENCIL_SIZE,
                    8)) {

                SDL_Log(
                    "Failed to configure OpenGL attributes: %s",
                    SDL_GetError()
                );

                shutdown();
                return false;
            }

            // ----------------------------------------------------
            // Create SDL window
            // ----------------------------------------------------

            m_window = SDL_CreateWindow(
                config.title.c_str(),
                config.width,
                config.height,
                SDL_WINDOW_OPENGL
            );

            if (!m_window) {
                SDL_Log(
                    "Failed to create SDL window: %s",
                    SDL_GetError()
                );

                shutdown();
                return false;
            }

            // ----------------------------------------------------
            // Create OpenGL context
            // ----------------------------------------------------

            m_context = SDL_GL_CreateContext(m_window);

            if (!m_context) {
                SDL_Log(
                    "Failed to create OpenGL context: %s",
                    SDL_GetError()
                );

                shutdown();
                return false;
            }

            // ----------------------------------------------------
            // Initialize GLAD
            // ----------------------------------------------------

            if (!gladLoadGL()) {
                SDL_Log("Failed to initialize GLAD.");

                shutdown();
                return false;
            }

            // ----------------------------------------------------
            // Initialize OpenGL renderer
            // ----------------------------------------------------

            m_renderer = std::make_unique<OpenGLRenderer>();

            if (!m_renderer->initialize()) {
                SDL_Log("Failed to initialize OpenGL renderer.");

                shutdown();
                return false;
            }

            // ----------------------------------------------------
            // Print OpenGL information
            // ----------------------------------------------------

            const GLubyte* vendor = glGetString(GL_VENDOR);
            const GLubyte* renderer = glGetString(GL_RENDERER);
            const GLubyte* version = glGetString(GL_VERSION);

            SDL_Log("OpenGL Context: 3.3 Core");

            SDL_Log(
                "Vendor: %s",
                vendor
                ? reinterpret_cast<const char*>(vendor)
                : "Unknown"
            );

            SDL_Log(
                "Renderer: %s",
                renderer
                ? reinterpret_cast<const char*>(renderer)
                : "Unknown"
            );

            SDL_Log(
                "OpenGL Version: %s",
                version
                ? reinterpret_cast<const char*>(version)
                : "Unknown"
            );

            m_running = true;

            SDL_Log("SDLGameEngine initialized successfully.");

            return true;
        }

        // --------------------------------------------------------
        // Main game loop - render-only compatibility version
        // --------------------------------------------------------

        void run(RenderCallback renderCallback) {
            runWithInput({}, std::move(renderCallback));
        }

        // --------------------------------------------------------
        // Main game loop - update and rendering compatibility API
        // --------------------------------------------------------

        void run(
            UpdateCallback updateCallback,
            RenderCallback renderCallback
        ) {
            std::function<void(float, const InputState&)> inputUpdateCallback;

            if (updateCallback) {
                inputUpdateCallback =
                    [callback = std::move(updateCallback)](
                        float deltaTime,
                        const InputState& /*input*/
                        ) {
                            callback(deltaTime);
                    };
            }

            runWithInput(
                std::move(inputUpdateCallback),
                std::move(renderCallback)
            );
        }

        // --------------------------------------------------------
        // Main game loop - input-aware update and rendering
        // --------------------------------------------------------

        void runWithInput(
            std::function<void(float, const InputState&)> updateCallback,
            RenderCallback renderCallback
        ) {

            if (!m_running || !m_renderer || !m_window) {
                return;
            }

            // ----------------------------------------------------
            // Initialize performance timer
            // ----------------------------------------------------

            const Uint64 performanceFrequency =
                SDL_GetPerformanceFrequency();

            if (performanceFrequency == 0) {
                SDL_Log("Failed to get performance counter frequency.");
                return;
            }

            Uint64 previousCounter = SDL_GetPerformanceCounter();

            // Maximum allowed delta time.
            constexpr float maxDeltaTime = 0.1f;

            SDL_Event event;

            // ----------------------------------------------------
            // Main loop
            // ----------------------------------------------------

            while (m_running) {

                // ------------------------------------------------
                // 1. Process SDL events
                // ------------------------------------------------

                while (SDL_PollEvent(&event)) {

                    if (event.type == SDL_EVENT_QUIT) {
                        m_running = false;
                    }

                    // Pass gamepad connection/disconnection events
                    // to the InputManager.
                    m_inputManager.processEvent(event);
                }

                if (!m_running) {
                    break;
                }

                // ------------------------------------------------
                // 2. Get current input actions
                // ------------------------------------------------

                const InputState input =
                    m_inputManager.getState();

                // ------------------------------------------------
                // 3. Calculate Delta Time
                // ------------------------------------------------

                const Uint64 currentCounter =
                    SDL_GetPerformanceCounter();

                const Uint64 elapsedTicks =
                    currentCounter - previousCounter;

                previousCounter = currentCounter;

                // Convert performance counter ticks into seconds.
                float deltaTime =
                    static_cast<float>(
                        static_cast<double>(elapsedTicks) /
                        static_cast<double>(performanceFrequency)
                        );

                // Prevent a very large update after a slow frame.
                if (deltaTime > maxDeltaTime) {
                    deltaTime = maxDeltaTime;
                }

                // ------------------------------------------------
                // 4. Update game state
                // ------------------------------------------------

                if (updateCallback) {
                    updateCallback(deltaTime, input);
                }

                // ------------------------------------------------
                // 5. Clear screen
                // ------------------------------------------------

                const Color backgroundColor = {
                    m_config.bgColor[0],
                    m_config.bgColor[1],
                    m_config.bgColor[2],
                    m_config.bgColor[3]
                };

                m_renderer->clear(backgroundColor);

                // ------------------------------------------------
                // 6. Render game
                // ------------------------------------------------

                if (renderCallback) {
                    renderCallback(*m_renderer);
                }

                // ------------------------------------------------
                // 7. Present frame
                // ------------------------------------------------

                SDL_GL_SwapWindow(m_window);
            }
        }

        // --------------------------------------------------------
        // Access ResourceManager
        // --------------------------------------------------------

        ResourceManager& getResourceManager() {
            return m_resourceManager;
        }

        // --------------------------------------------------------
        // Shutdown engine
        // --------------------------------------------------------

        void shutdown() {

            m_running = false;

            // Close gamepad before shutting down SDL.
            m_inputManager.shutdown();

            // Destroy textures before the OpenGL context.
            m_resourceManager.clear();

            // Destroy renderer and its OpenGL resources.
            if (m_renderer) {
                m_renderer.reset();
            }

            // Destroy OpenGL context.
            if (m_context) {

                if (!SDL_GL_DestroyContext(m_context)) {
                    SDL_Log(
                        "Failed to destroy OpenGL context: %s",
                        SDL_GetError()
                    );
                }

                m_context = nullptr;
            }

            // Destroy SDL window.
            if (m_window) {
                SDL_DestroyWindow(m_window);
                m_window = nullptr;
            }

            // Shutdown SDL.
            if (m_sdlInitialized) {
                SDL_Quit();
                m_sdlInitialized = false;
            }
        }

        // --------------------------------------------------------
        // State
        // --------------------------------------------------------

        bool isRunning() const {
            return m_running;
        }

    private:

        bool m_running = false;
        bool m_sdlInitialized = false;

        SDL_Window* m_window = nullptr;
        SDL_GLContext m_context = nullptr;

        // Engine owns the InputManager.
        InputManager m_inputManager;

        // Engine owns the ResourceManager.
        ResourceManager m_resourceManager;

        // Engine owns the abstract Renderer.
        std::unique_ptr<Renderer> m_renderer;

        EngineConfig m_config;
    };

    // ============================================================
    // Public Engine implementation
    // ============================================================

    Engine::Engine()
        : m_impl(std::make_unique<Impl>())
    {
    }

    Engine::Engine(const EngineConfig& config)
        : Engine()
    {
        if (!initialize(config)) {
            throw std::runtime_error(
                "Failed to initialize SDLGameEngine."
            );
        }
    }

    Engine::~Engine() = default;

    bool Engine::initialize(const EngineConfig& config) {
        return m_impl->initialize(config);
    }

    // ------------------------------------------------------------
    // Run a complete Level
    // ------------------------------------------------------------

    void Engine::run(std::unique_ptr<Level> level) {

        if (!level) {
            throw std::invalid_argument(
                "Cannot run the engine with a null Level."
            );
        }

        // Keep ownership of the level for the entire game loop.
        // The callbacks use this pointer while the unique_ptr
        // remains alive in this function.
        Level* activeLevel = level.get();

        m_impl->runWithInput(
            [activeLevel](
                float deltaTime,
                const InputState& input
                ) {
                    activeLevel->update(deltaTime, input);
            },

            [activeLevel](Renderer& renderer) {
                activeLevel->render(renderer);
            }
        );

        // The Level is destroyed here, before the Engine itself.
    }

    // ------------------------------------------------------------
    // Render-only run
    // ------------------------------------------------------------

    void Engine::run(RenderCallback renderCallback) {
        m_impl->run(std::move(renderCallback));
    }

    // ------------------------------------------------------------
    // Update + Render run
    // ------------------------------------------------------------

    void Engine::run(
        UpdateCallback updateCallback,
        RenderCallback renderCallback
    ) {
        m_impl->run(
            std::move(updateCallback),
            std::move(renderCallback)
        );
    }

    void Engine::shutdown() {
        m_impl->shutdown();
    }

    bool Engine::isRunning() const {
        return m_impl->isRunning();
    }

    ResourceManager& Engine::getResourceManager() {
        return m_impl->getResourceManager();
    }

} // namespace SDLGameEngine