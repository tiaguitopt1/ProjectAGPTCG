
#pragma once

#include <cstdint>

namespace SDLGameEngine {

    class OpenGLRenderer;
    class ResourceManager;

    class Texture {
    public:

        Texture() = default;

        ~Texture();

        // A texture represents an OpenGL resource.
        // Copying it would create multiple owners of the same resource.

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        Texture(Texture&&) = delete;
        Texture& operator=(Texture&&) = delete;


        // Information about the image.

        int getWidth() const noexcept;

        int getHeight() const noexcept;

        bool isValid() const noexcept;


    private:

        // Only the engine's resource manager can load textures.
        friend class ResourceManager;

        // The OpenGL renderer can access the internal texture handle.
        friend class OpenGLRenderer;

        // Loads a BMP file and creates its OpenGL texture.
        // The path must be resolved by the ResourceManager.

        bool loadBMP(const char* filePath);


        // OpenGL texture ID.
        // We use an integer instead of GLuint so this public header
        // does not need to include any OpenGL headers.

        std::uint32_t m_id = 0;

        int m_width = 0;
        int m_height = 0;
    };

} // namespace SDLGameEngine
