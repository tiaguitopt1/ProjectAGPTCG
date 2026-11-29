
#include "SDLGameEngine/Engine.h"
#include "SDLGameEngine/Renderer.h"
#include "SDLGameEngine/ResourceManager.h"

#include "Platform/Platform.h"
#include "Renderer/OpenGLRenderer.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <memory>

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
            // Initialize SDL3
            // ----------------------------------------------------

            if (!SDL_Init(SDL_INIT_VIDEO)) {
                SDL_Log("SDL_Init failed: %s", SDL_GetError());

                SDL_Quit();

                return false;
            }

            m_sdlInitialized = true;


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
        // Main game loop
        // --------------------------------------------------------

        void run(RenderCallback renderCallback) {

            if (!m_running || !m_renderer || !m_window) {
                return;
            }

            SDL_Event event;

            while (m_running) {

                // Process SDL events.
                while (SDL_PollEvent(&event)) {

                    if (event.type == SDL_EVENT_QUIT) {
                        m_running = false;
                    }
                }

                if (!m_running) {
                    break;
                }


                // ------------------------------------------------
                // Clear background
                // ------------------------------------------------

                const Color backgroundColor = {
                    m_config.bgColor[0],
                    m_config.bgColor[1],
                    m_config.bgColor[2],
                    m_config.bgColor[3]
                };

                m_renderer->clear(backgroundColor);


                // ------------------------------------------------
                // Execute game's rendering callback
                // ------------------------------------------------

                if (renderCallback) {
                    renderCallback(*m_renderer);
                }


                // ------------------------------------------------
                // Present frame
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


            // IMPORTANT:
            // Textures must be destroyed while the OpenGL
            // context is still alive.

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

    Engine::~Engine() = default;


    bool Engine::initialize(const EngineConfig& config) {
        return m_impl->initialize(config);
    }


    void Engine::run(RenderCallback renderCallback) {
        m_impl->run(renderCallback);
    }


    void Engine::shutdown() {
        m_impl->shutdown();
    }


    bool Engine::isRunning() const {
        return m_impl->isRunning();
    }


    // ------------------------------------------------------------
    // Public ResourceManager access
    // ------------------------------------------------------------

    ResourceManager& Engine::getResourceManager() {
        return m_impl->getResourceManager();
    }

} // namespace SDLGameEngine
