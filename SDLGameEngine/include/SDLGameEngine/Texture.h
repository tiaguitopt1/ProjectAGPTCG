#pragma once

#include <cstdint>

namespace SDLGameEngine {

    class OpenGLRenderer;
    class ResourceManager;

    class Texture {
    public:
        Texture() = default;

        ~Texture();

        // A texture owns an OpenGL resource, so it cannot be copied or moved.
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        Texture(Texture&&) = delete;
        Texture& operator=(Texture&&) = delete;

        int getWidth() const noexcept;

        int getHeight() const noexcept;

        bool isValid() const noexcept;

    private:
        friend class ResourceManager;
        friend class OpenGLRenderer;

        // ResourceManager resolves the file path before loading the BMP.
        bool loadBMP(const char* filePath);

        // Use an integer here to avoid including OpenGL headers in this file.
        std::uint32_t m_id = 0;

        int m_width = 0;
        int m_height = 0;
    };

}