
#include "SDLGameEngine/Texture.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>

namespace SDLGameEngine {

    // ------------------------------------------------------------
    // SDL Surface RAII helper
    // ------------------------------------------------------------

    struct SurfaceDeleter {
        void operator()(SDL_Surface* surface) const noexcept {
            SDL_DestroySurface(surface);
        }
    };

    using SurfacePtr = std::unique_ptr<SDL_Surface, SurfaceDeleter>;


    // ------------------------------------------------------------
    // Transparency color helper
    // ------------------------------------------------------------

    static bool isTransparencyKey(const std::uint8_t* pixel)
    {
        // Original magenta: RGB(255, 0, 255)

        const bool isMagenta =
            pixel[0] == 255 &&
            pixel[1] == 0 &&
            pixel[2] == 255;


        // Almost black: RGB(1, 1, 1)

        const bool isAlmostBlack =
            pixel[0] == 1 &&
            pixel[1] == 1 &&
            pixel[2] == 1;


        // Very dark blue: RGB(2, 3, 5)

        const bool isDarkBlue =
            pixel[0] == 2 &&
            pixel[1] == 3 &&
            pixel[2] == 5;


        // Green: RGB(56, 222, 12)

        const bool isGreen =
            pixel[0] == 56 &&
            pixel[1] == 222 &&
            pixel[2] == 12;


        // Correct muted magenta:
        // RGB(185, 0, 185)
        //
        // Identified from Blocks.bmp at:
        // Position X = 194, Y = 163
        // Size = 28 x 25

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


    // ------------------------------------------------------------
    // Constructor / Destructor
    // ------------------------------------------------------------

    Texture::~Texture()
    {
        // OpenGL resources must be deleted while the context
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
        // 1. Load BMP into CPU memory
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
        // 2. Convert image to RGBA32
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

        sourceSurface.reset();


        // --------------------------------------------------------
        // 3. Validate image data
        // --------------------------------------------------------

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


        // --------------------------------------------------------
        // 4. Save the original pixels
        // --------------------------------------------------------

        const std::size_t pixelDataSize =
            pitch * static_cast<std::size_t>(height);

        std::vector<std::uint8_t> originalPixels(pixelDataSize);

        std::memcpy(
            originalPixels.data(),
            pixels,
            pixelDataSize
        );


        // --------------------------------------------------------
        // 5. Convert transparency colors and remove edge halos
        // --------------------------------------------------------

        // Transparency keys:
        //
        // Magenta:       RGB(255, 0, 255)
        // Almost black:  RGB(1, 1, 1)
        // Dark blue:     RGB(2, 3, 5)
        // Green:         RGB(56, 222, 12)
        // Muted magenta: RGB(185, 0, 185)
        //
        // Pixels matching any of these colors receive Alpha = 0.
        //
        // Their RGB values are replaced with the color of the
        // nearest opaque neighbor within a 3x3 neighborhood.
        //
        // This prevents GL_LINEAR filtering from mixing the
        // transparency colors into visible sprite edges.

        for (int y = 0; y < height; ++y) {

            std::uint8_t* row =
                pixels +
                static_cast<std::size_t>(y) * pitch;

            for (int x = 0; x < width; ++x) {

                std::uint8_t* pixel = row + x * 4;


                // Opaque pixel: preserve RGB and set full alpha.

                if (!isTransparencyKey(pixel)) {
                    pixel[3] = 255;
                    continue;
                }


                // Transparent pixel.

                pixel[3] = 0;

                const std::uint8_t* nearestOpaquePixel = nullptr;

                int nearestDistance = 3;


                // Search the eight surrounding pixels.
                // Always read from originalPixels so previous
                // changes do not affect this search.

                for (int offsetY = -1; offsetY <= 1; ++offsetY) {

                    for (int offsetX = -1; offsetX <= 1; ++offsetX) {

                        if (offsetX == 0 && offsetY == 0) {
                            continue;
                        }

                        const int neighborX = x + offsetX;
                        const int neighborY = y + offsetY;


                        // Stay inside the image boundaries.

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


                        // Ignore all transparency colors.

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


                // Copy only RGB.
                // Alpha must remain zero.

                if (nearestOpaquePixel != nullptr) {
                    pixel[0] = nearestOpaquePixel[0];
                    pixel[1] = nearestOpaquePixel[1];
                    pixel[2] = nearestOpaquePixel[2];
                }
            }
        }


        // --------------------------------------------------------
        // 6. Create OpenGL texture
        // --------------------------------------------------------

        GLuint newTexture = 0;

        glGenTextures(1, &newTexture);

        if (newTexture == 0) {
            SDL_Log("Failed to create OpenGL texture.");
            return false;
        }


        // --------------------------------------------------------
        // 7. Save existing OpenGL state
        // --------------------------------------------------------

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


        // --------------------------------------------------------
        // 8. Configure texture filtering
        // --------------------------------------------------------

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


        // --------------------------------------------------------
        // 9. Configure pixel upload
        // --------------------------------------------------------

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glPixelStorei(
            GL_UNPACK_ROW_LENGTH,
            rgbaSurface->pitch / 4
        );


        // --------------------------------------------------------
        // 10. Upload pixels to GPU
        // --------------------------------------------------------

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


        // --------------------------------------------------------
        // 11. Restore previous OpenGL state
        // --------------------------------------------------------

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


        // --------------------------------------------------------
        // 12. Store texture information
        // --------------------------------------------------------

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

} // namespace SDLGameEngine
