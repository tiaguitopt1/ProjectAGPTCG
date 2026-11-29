
#include "SDLGameEngine/Texture.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <cstddef>
#include <cstdint>
#include <memory>

namespace SDLGameEngine {

    // ------------------------------------------------------------
    // SDL Surface RAII helper
    // ------------------------------------------------------------

    // SDL_LoadBMP and SDL_ConvertSurface return SDL_Surface pointers.
    // This deleter ensures that every surface is destroyed automatically.

    struct SurfaceDeleter {
        void operator()(SDL_Surface* surface) const noexcept {
            SDL_DestroySurface(surface);
        }
    };

    using SurfacePtr = std::unique_ptr<SDL_Surface, SurfaceDeleter>;


    // ------------------------------------------------------------
    // Constructor / Destructor
    // ------------------------------------------------------------

    Texture::~Texture()
    {
        // OpenGL resources must be deleted while the OpenGL context
        // is still alive.

        if (m_id != 0) {
            const GLuint textureId = static_cast<GLuint>(m_id);

            glDeleteTextures(1, &textureId);

            m_id = 0;
        }
    }


    // ------------------------------------------------------------
    // Getters
    // ------------------------------------------------------------

    int Texture::getWidth() const noexcept
    {
        return m_width;
    }


    int Texture::getHeight() const noexcept
    {
        return m_height;
    }


    bool Texture::isValid() const noexcept
    {
        return m_id != 0;
    }


    // ------------------------------------------------------------
    // BMP loading
    // ------------------------------------------------------------

    bool Texture::loadBMP(const char* filePath)
    {
        if (filePath == nullptr || filePath[0] == '\0') {
            SDL_Log("Texture: invalid file path.");
            return false;
        }


        // --------------------------------------------------------
        // 1. Load the BMP into CPU memory
        // --------------------------------------------------------

        SurfacePtr sourceSurface(SDL_LoadBMP(filePath));

        if (!sourceSurface) {
            SDL_Log(
                "Failed to load BMP '%s': %s",
                filePath,
                SDL_GetError()
            );

            return false;
        }


        // --------------------------------------------------------
        // 2. Convert the image to a consistent RGBA format
        // --------------------------------------------------------

        SurfacePtr rgbaSurface(
            SDL_ConvertSurface(
                sourceSurface.get(),
                SDL_PIXELFORMAT_RGBA32
            )
        );

        if (!rgbaSurface) {
            SDL_Log(
                "Failed to convert BMP '%s': %s",
                filePath,
                SDL_GetError()
            );

            return false;
        }


        // We no longer need the original surface.
        sourceSurface.reset();


        // --------------------------------------------------------
        // 3. Validate image data
        // --------------------------------------------------------

        if (!rgbaSurface->pixels ||
            rgbaSurface->w <= 0 ||
            rgbaSurface->h <= 0 ||
            rgbaSurface->pitch < rgbaSurface->w * 4) {

            SDL_Log("Invalid image data in '%s'.", filePath);

            return false;
        }


        // --------------------------------------------------------
        // 4. Convert magenta into transparency
        // --------------------------------------------------------

        // The professor's specification defines magenta RGB(255, 0, 255)
        // as the transparency colour used by the BMP spritesheets.

        auto* pixels =
            static_cast<std::uint8_t*>(rgbaSurface->pixels);

        for (int y = 0; y < rgbaSurface->h; ++y) {

            std::uint8_t* row =
                pixels +
                static_cast<std::size_t>(y) *
                static_cast<std::size_t>(rgbaSurface->pitch);

            for (int x = 0; x < rgbaSurface->w; ++x) {

                std::uint8_t* pixel = row + x * 4;

                const bool isMagenta =
                    pixel[0] == 255 &&
                    pixel[1] == 0 &&
                    pixel[2] == 255;

                if (isMagenta) {
                    pixel[3] = 0;
                }
                else {
                    pixel[3] = 255;
                }
            }
        }


        // --------------------------------------------------------
        // 5. Create an OpenGL texture
        // --------------------------------------------------------

        GLuint newTexture = 0;

        glGenTextures(1, &newTexture);

        if (newTexture == 0) {
            SDL_Log("Failed to create OpenGL texture.");

            return false;
        }


        // Save existing OpenGL state.

        GLint previousTextureBinding = 0;
        GLint previousUnpackAlignment = 4;

        glGetIntegerv(
            GL_TEXTURE_BINDING_2D,
            &previousTextureBinding
        );

        glGetIntegerv(
            GL_UNPACK_ALIGNMENT,
            &previousUnpackAlignment
        );


        glBindTexture(GL_TEXTURE_2D, newTexture);


        // Texture filtering.

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MIN_FILTER,
            GL_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MAG_FILTER,
            GL_LINEAR
        );


        // Prevent texture coordinates outside 0-1 from wrapping.

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_S,
            GL_CLAMP_TO_EDGE
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_T,
            GL_CLAMP_TO_EDGE
        );


        // Configure the way OpenGL reads pixels from CPU memory.

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);


        // Upload image pixels to the GPU.

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            rgbaSurface->w,
            rgbaSurface->h,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            rgbaSurface->pixels
        );


        // Restore previous OpenGL state.

        glBindTexture(
            GL_TEXTURE_2D,
            static_cast<GLuint>(previousTextureBinding)
        );

        glPixelStorei(
            GL_UNPACK_ALIGNMENT,
            previousUnpackAlignment
        );


        // --------------------------------------------------------
        // 6. Store the new texture information
        // --------------------------------------------------------

        // If this object already owned a texture, release it now.

        if (m_id != 0) {
            const GLuint oldTexture =
                static_cast<GLuint>(m_id);

            glDeleteTextures(1, &oldTexture);
        }

        m_id = static_cast<std::uint32_t>(newTexture);

        m_width = rgbaSurface->w;
        m_height = rgbaSurface->h;


        SDL_Log(
            "Loaded texture: %s (%d x %d)",
            filePath,
            m_width,
            m_height
        );

        // rgbaSurface is automatically destroyed here.
        // The image pixels now belong to the OpenGL texture.

        return true;
    }

} // namespace SDLGameEngine
