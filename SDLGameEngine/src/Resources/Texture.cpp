#include "SDLGameEngine/Texture.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>

namespace SDLGameEngine {

    struct SurfaceDeleter {
        void operator()(SDL_Surface* surface) const noexcept {
            SDL_DestroySurface(surface);
        }
    };

    using SurfacePtr = std::unique_ptr<SDL_Surface, SurfaceDeleter>;


    // These RGB values are treated as transparent in the sprite assets.
    static bool isTransparencyKey(const std::uint8_t* pixel)
    {
        const bool isMagenta =
            pixel[0] == 255 &&
            pixel[1] == 0 &&
            pixel[2] == 255;

        const bool isAlmostBlack =
            pixel[0] == 1 &&
            pixel[1] == 1 &&
            pixel[2] == 1;

        const bool isDarkBlue =
            pixel[0] == 2 &&
            pixel[1] == 3 &&
            pixel[2] == 5;

        const bool isGreen =
            pixel[0] == 56 &&
            pixel[1] == 222 &&
            pixel[2] == 12;

        // Extra transparency color used in Blocks.bmp.
        const bool isMutedMagenta =
            pixel[0] == 185 &&
            pixel[1] == 0 &&
            pixel[2] == 185;

        return isMagenta ||
            isAlmostBlack ||
            isDarkBlue ||
            isGreen ||
            isMutedMagenta;
    }


    Texture::~Texture()
    {
        // The OpenGL context must still exist when deleting the texture.
        if (m_id != 0) {
            const GLuint textureId = static_cast<GLuint>(m_id);

            glDeleteTextures(1, &textureId);

            m_id = 0;
        }
    }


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


    bool Texture::loadBMP(const char* filePath)
    {
        if (filePath == nullptr || filePath[0] == '\0') {
            SDL_Log("Texture: invalid file path.");
            return false;
        }

        SurfacePtr sourceSurface(SDL_LoadBMP(filePath));

        if (!sourceSurface) {
            SDL_Log(
                "Failed to load BMP '%s': %s",
                filePath,
                SDL_GetError()
            );

            return false;
        }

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

        sourceSurface.reset();

        if (!rgbaSurface->pixels ||
            rgbaSurface->w <= 0 ||
            rgbaSurface->h <= 0 ||
            rgbaSurface->pitch < rgbaSurface->w * 4 ||
            rgbaSurface->pitch % 4 != 0) {

            SDL_Log("Invalid image data in '%s'.", filePath);

            return false;
        }

        const int width = rgbaSurface->w;
        const int height = rgbaSurface->h;

        const std::size_t pitch =
            static_cast<std::size_t>(rgbaSurface->pitch);

        auto* pixels =
            static_cast<std::uint8_t*>(rgbaSurface->pixels);

        const std::size_t pixelDataSize =
            pitch * static_cast<std::size_t>(height);

        std::vector<std::uint8_t> originalPixels(pixelDataSize);

        std::memcpy(
            originalPixels.data(),
            pixels,
            pixelDataSize
        );


        // Clear transparency keys and copy nearby RGB values to avoid
        // colored edges when OpenGL uses linear texture filtering.

        for (int y = 0; y < height; ++y) {

            std::uint8_t* row =
                pixels +
                static_cast<std::size_t>(y) * pitch;

            for (int x = 0; x < width; ++x) {

                std::uint8_t* pixel = row + x * 4;

                if (!isTransparencyKey(pixel)) {
                    pixel[3] = 255;
                    continue;
                }

                pixel[3] = 0;

                const std::uint8_t* nearestOpaquePixel = nullptr;

                int nearestDistance = 3;

                // Always read from the original image so previous changes
                // do not affect the neighbouring pixel search.

                for (int offsetY = -1; offsetY <= 1; ++offsetY) {

                    for (int offsetX = -1; offsetX <= 1; ++offsetX) {

                        if (offsetX == 0 && offsetY == 0) {
                            continue;
                        }

                        const int neighborX = x + offsetX;
                        const int neighborY = y + offsetY;

                        if (neighborX < 0 ||
                            neighborY < 0 ||
                            neighborX >= width ||
                            neighborY >= height) {

                            continue;
                        }

                        const std::size_t neighborOffset =
                            static_cast<std::size_t>(neighborY) * pitch +
                            static_cast<std::size_t>(neighborX) * 4;

                        const std::uint8_t* neighbor =
                            originalPixels.data() + neighborOffset;

                        if (isTransparencyKey(neighbor)) {
                            continue;
                        }

                        const int distance =
                            offsetX * offsetX +
                            offsetY * offsetY;

                        if (distance < nearestDistance) {
                            nearestDistance = distance;
                            nearestOpaquePixel = neighbor;
                        }
                    }
                }

                if (nearestOpaquePixel != nullptr) {
                    pixel[0] = nearestOpaquePixel[0];
                    pixel[1] = nearestOpaquePixel[1];
                    pixel[2] = nearestOpaquePixel[2];
                }
            }
        }


        GLuint newTexture = 0;

        glGenTextures(1, &newTexture);

        if (newTexture == 0) {
            SDL_Log("Failed to create OpenGL texture.");
            return false;
        }


        // Save the current OpenGL state so texture loading does not
        // interfere with other rendering operations.

        GLint previousTextureBinding = 0;
        GLint previousUnpackAlignment = 4;
        GLint previousUnpackRowLength = 0;

        glGetIntegerv(
            GL_TEXTURE_BINDING_2D,
            &previousTextureBinding
        );

        glGetIntegerv(
            GL_UNPACK_ALIGNMENT,
            &previousUnpackAlignment
        );

        glGetIntegerv(
            GL_UNPACK_ROW_LENGTH,
            &previousUnpackRowLength
        );

        glBindTexture(GL_TEXTURE_2D, newTexture);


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


        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // SDL surfaces can have padding at the end of each row.
        glPixelStorei(
            GL_UNPACK_ROW_LENGTH,
            rgbaSurface->pitch / 4
        );


        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            width,
            height,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            rgbaSurface->pixels
        );


        glBindTexture(
            GL_TEXTURE_2D,
            static_cast<GLuint>(previousTextureBinding)
        );

        glPixelStorei(
            GL_UNPACK_ALIGNMENT,
            previousUnpackAlignment
        );

        glPixelStorei(
            GL_UNPACK_ROW_LENGTH,
            previousUnpackRowLength
        );


        // Replace the previous texture, if this object already had one.
        if (m_id != 0) {

            const GLuint oldTexture =
                static_cast<GLuint>(m_id);

            glDeleteTextures(1, &oldTexture);
        }

        m_id = static_cast<std::uint32_t>(newTexture);

        m_width = width;
        m_height = height;

        SDL_Log(
            "Loaded texture: %s (%d x %d)",
            filePath,
            m_width,
            m_height
        );

        return true;
    }

}