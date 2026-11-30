#pragma once

#include "SDLGameEngine/Renderer.h"

#include <glad/glad.h>

namespace SDLGameEngine {

    class OpenGLRenderer final : public Renderer {
    public:
        OpenGLRenderer();

        ~OpenGLRenderer() override;

        // OpenGL resources must not be copied or moved.
        OpenGLRenderer(const OpenGLRenderer&) = delete;
        OpenGLRenderer& operator=(const OpenGLRenderer&) = delete;

        OpenGLRenderer(OpenGLRenderer&&) = delete;
        OpenGLRenderer& operator=(OpenGLRenderer&&) = delete;

        // Must be called after the OpenGL context and GLAD
        // have been initialized.
        bool initialize() override;

        void clear(const Color& color) override;

        void drawRectangle(
            const Rectangle& rectangle,
            const Color& color
        ) override;

        // Draw a selected region of a texture.
        void drawTexture(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination
        ) override;

    private:
        GLuint m_program = 0;
        GLuint m_vao = 0;
        GLuint m_vbo = 0;

        GLint m_colorUniform = -1;
        GLint m_textureUniform = -1;
        GLint m_useTextureUniform = -1;

        bool initializeShaders();

        void destroyResources();

        // Updates vertex positions and texture coordinates.
        bool updateGeometry(
            const Rectangle& destination,
            float u0,
            float v0,
            float u1,
            float v1
        );
    };

} // namespace SDLGameEngine