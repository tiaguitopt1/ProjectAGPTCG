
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
#include <string>

namespace SDLGameEngine {

    namespace {

        // ------------------------------------------------------------
        // SDL subsystem RAII
        // ------------------------------------------------------------

        class SdlSubsystem final {
        public:

            SdlSubsystem() {
                if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
                    throw std::runtime_error(
                        std::string("SDL_Init failed: ") + SDL_GetError()
                    );
                }
            }

            ~SdlSubsystem() {
                SDL_Quit();
            }

            SdlSubsystem(const SdlSubsystem&) = delete;
            SdlSubsystem& operator=(const SdlSubsystem&) = delete;

            SdlSubsystem(SdlSubsystem&&) = delete;
            SdlSubsystem& operator=(SdlSubsystem&&) = delete;
        };


        // ------------------------------------------------------------
        // SDL Window RAII
        // ------------------------------------------------------------

        class SdlWindow final {
        public:

            explicit SdlWindow(const EngineConfig& config)
                : m_window(
                    SDL_CreateWindow(
                        config.title.c_str(),
                        config.width,
                        config.height,
                        SDL_WINDOW_OPENGL
                    )
                )
            {
                if (m_window == nullptr) {
                    throw std::runtime_error(
                        std::string("Failed to create SDL window: ") +
                        SDL_GetError()
                    );
                }
            }

            ~SdlWindow() {
                if (m_window != nullptr) {
                    SDL_DestroyWindow(m_window);
                    m_window = nullptr;
                }
            }

            SdlWindow(const SdlWindow&) = delete;
            SdlWindow& operator=(const SdlWindow&) = delete;

            SdlWindow(SdlWindow&&) = delete;
            SdlWindow& operator=(SdlWindow&&) = delete;

            SDL_Window* get() const noexcept {
                return m_window;
            }

        private:

            SDL_Window* m_window = nullptr;
        };


        // ------------------------------------------------------------
        // OpenGL Context RAII
        // ------------------------------------------------------------

        class OpenGLContext final {
        public:

            explicit OpenGLContext(SDL_Window* window)
                : m_context(
                    window != nullptr
                    ? SDL_GL_CreateContext(window)
                    : nullptr
                )
            {
                if (m_context == nullptr) {
                    throw std::runtime_error(
                        std::string("Failed to create OpenGL context: ") +
                        SDL_GetError()
                    );
                }
            }

            ~OpenGLContext() {
                if (m_context != nullptr) {

                    if (!SDL_GL_DestroyContext(m_context)) {
                        SDL_Log(
                            "Failed to destroy OpenGL context: %s",
                            SDL_GetError()
                        );
                    }

                    m_context = nullptr;
                }
            }

            OpenGLContext(const OpenGLContext&) = delete;
            OpenGLContext& operator=(const OpenGLContext&) = delete;

            OpenGLContext(OpenGLContext&&) = delete;
            OpenGLContext& operator=(OpenGLContext&&) = delete;

        private:

            SDL_GLContext m_context = nullptr;
        };

    } // namespace


    // ================================================================
    // ENGINE INTERNAL IMPLEMENTATION
    // ================================================================

    class Engine::Impl {
    public:

        Impl() = default;

        ~Impl() {
            shutdown();
        }


        // ------------------------------------------------------------
        // Initialize engine
        // ------------------------------------------------------------

        bool initialize(const EngineConfig& config) {

            // Prevent accidental double initialization.
            if (m_sdl ||
                m_window ||
                m_context ||
                m_renderer) {

                SDL_Log("Engine is already initialized.");
                return false;
            }

            m_config = config;

            try {

                // ----------------------------------------------------
                // Initialize SDL
                // ----------------------------------------------------

                m_sdl = std::make_unique<SdlSubsystem>();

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

                    throw std::runtime_error(
                        std::string("Failed to configure OpenGL attributes: ") +
                        SDL_GetError()
                    );
                }

                // ----------------------------------------------------
                // Create SDL Window
                // ----------------------------------------------------

                m_window = std::make_unique<SdlWindow>(config);

                // ----------------------------------------------------
                // Create OpenGL Context
                // ----------------------------------------------------

                m_context = std::make_unique<OpenGLContext>(
                    m_window->get()
                );

                // ----------------------------------------------------
                // Initialize GLAD
                // ----------------------------------------------------

                if (!gladLoadGL()) {
                    throw std::runtime_error(
                        "Failed to initialize GLAD."
                    );
                }

                // ----------------------------------------------------
                // Configure OpenGL viewport
                // ----------------------------------------------------

                int drawableWidth = 0;
                int drawableHeight = 0;

                if (!SDL_GetWindowSizeInPixels(
                    m_window->get(),
                    &drawableWidth,
                    &drawableHeight
                ) || drawableWidth <= 0 || drawableHeight <= 0) {

                    throw std::runtime_error(
                        std::string("Failed to get drawable window size: ") +
                        SDL_GetError()
                    );
                }

                glViewport(
                    0,
                    0,
                    drawableWidth,
                    drawableHeight
                );

                // ----------------------------------------------------
                // Initialize OpenGL Renderer
                // ----------------------------------------------------

                m_renderer = std::make_unique<OpenGLRenderer>(
                    m_resourceManager
                );

                if (!m_renderer->initialize(
                    config.width,
                    config.height
                )) {

                    throw std::runtime_error(
                        "Failed to initialize OpenGL renderer."
                    );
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
            catch (const std::exception& exception) {

                SDL_Log(
                    "Engine initialization failed: %s",
                    exception.what()
                );

                shutdown();

                return false;
            }
            catch (...) {

                SDL_Log(
                    "Engine initialization failed with an unknown error."
                );

                shutdown();

                return false;
            }
        }


        // ------------------------------------------------------------
        // Main game loop - render-only compatibility version
        // ------------------------------------------------------------

        void run(RenderCallback renderCallback) {
            runWithInput({}, std::move(renderCallback));
        }


        // ------------------------------------------------------------
        // Main game loop - update and rendering compatibility API
        // ------------------------------------------------------------

        void run(
            UpdateCallback updateCallback,
            RenderCallback renderCallback
        ) {
            std::function<void(float, const InputState&)> inputUpdateCallback;

            if (updateCallback) {

                inputUpdateCallback =
                    [callback = std::move(updateCallback)](
                        float deltaTime,
                        const InputState&
                        ) {
                            callback(deltaTime);
                    };
            }

            runWithInput(
                std::move(inputUpdateCallback),
                std::move(renderCallback)
            );
        }


        // ------------------------------------------------------------
        // Main game loop - input-aware update and rendering
        // ------------------------------------------------------------

        void runWithInput(
            std::function<void(float, const InputState&)> updateCallback,
            RenderCallback renderCallback
        ) {

            if (!m_running || !m_renderer || !m_window) {
                return;
            }

            // --------------------------------------------------------
            // Initialize performance timer
            // --------------------------------------------------------

            const Uint64 performanceFrequency =
                SDL_GetPerformanceFrequency();

            if (performanceFrequency == 0) {
                SDL_Log(
                    "Failed to get performance counter frequency."
                );
                return;
            }

            Uint64 previousCounter = SDL_GetPerformanceCounter();

            constexpr float maxDeltaTime = 0.1f;

            SDL_Event event;

            // --------------------------------------------------------
            // Main loop
            // --------------------------------------------------------

            while (m_running) {

                // ----------------------------------------------------
                // 1. Process SDL events
                // ----------------------------------------------------

                while (SDL_PollEvent(&event)) {

                    if (event.type == SDL_EVENT_QUIT) {
                        m_running = false;
                    }
                    else if (
                        event.type ==
                        SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED
                        ) {

                        const int drawableWidth = event.window.data1;
                        const int drawableHeight = event.window.data2;

                        if (drawableWidth > 0 && drawableHeight > 0) {

                            glViewport(
                                0,
                                0,
                                drawableWidth,
                                drawableHeight
                            );
                        }
                    }

                    // Pass gamepad connection/disconnection events
                    // to the InputManager.

                    m_inputManager.processEvent(event);
                }

                if (!m_running) {
                    break;
                }

                // ----------------------------------------------------
                // 2. Get current input actions
                // ----------------------------------------------------

                const InputState input =
                    m_inputManager.getState();

                // ----------------------------------------------------
                // 3. Calculate Delta Time
                // ----------------------------------------------------

                const Uint64 currentCounter =
                    SDL_GetPerformanceCounter();

                const Uint64 elapsedTicks =
                    currentCounter - previousCounter;

                previousCounter = currentCounter;

                float deltaTime =
                    static_cast<float>(
                        static_cast<double>(elapsedTicks) /
                        static_cast<double>(performanceFrequency)
                        );

                if (deltaTime > maxDeltaTime) {
                    deltaTime = maxDeltaTime;
                }

                // ----------------------------------------------------
                // 4. Update game state
                // ----------------------------------------------------

                if (updateCallback) {
                    updateCallback(deltaTime, input);
                }

                // ----------------------------------------------------
                // 5. Clear screen
                // ----------------------------------------------------

                const Color backgroundColor = {
                    m_config.bgColor[0],
                    m_config.bgColor[1],
                    m_config.bgColor[2],
                    m_config.bgColor[3]
                };

                m_renderer->clear(backgroundColor);

                // ----------------------------------------------------
                // 6. Render game
                // ----------------------------------------------------

                if (renderCallback) {
                    renderCallback(*m_renderer);
                }

                // ----------------------------------------------------
                // 7. Present frame
                // ----------------------------------------------------

                SDL_GL_SwapWindow(m_window->get());
            }
        }


        // ------------------------------------------------------------
        // Access ResourceManager
        // ------------------------------------------------------------

        ResourceManager& getResourceManager() {
            return m_resourceManager;
        }


        // ------------------------------------------------------------
        // Shutdown engine
        // ------------------------------------------------------------

        void shutdown() {

            m_running = false;

            // 1. Close the gamepad before shutting down SDL.

            m_inputManager.shutdown();

            // 2. Destroy renderer-owned VAO/VBO objects.

            m_renderer.reset();

            // 3. Destroy cached OpenGL resources while the context
            //    is still alive.

            m_resourceManager.clear();

            // 4. Destroy OpenGL context.

            m_context.reset();

            // 5. Destroy SDL Window.

            m_window.reset();

            // 6. Shutdown SDL subsystem.

            m_sdl.reset();
        }


        // ------------------------------------------------------------
        // State
        // ------------------------------------------------------------

        bool isRunning() const {
            return m_running;
        }


    private:

        bool m_running = false;

        // Engine-owned RAII wrappers.
        //
        // Declaration order also reflects dependency order:
        // SDL -> Window -> OpenGL Context.

        std::unique_ptr<SdlSubsystem> m_sdl;

        std::unique_ptr<SdlWindow> m_window;

        std::unique_ptr<OpenGLContext> m_context;

        InputManager m_inputManager;

        ResourceManager m_resourceManager;

        std::unique_ptr<Renderer> m_renderer;

        EngineConfig m_config;
    };


    // ================================================================
    // PUBLIC ENGINE IMPLEMENTATION
    // ================================================================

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
