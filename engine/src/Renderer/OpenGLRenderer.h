#pragma once

#include "SDLGameEngine/Renderer.h"
#include <glad/glad.h>

namespace SDLGameEngine {

    class OpenGLRenderer final : public Renderer {
    public:
        OpenGLRenderer();
        ~OpenGLRenderer() override;

        // Prevent copying and moving OpenGL resources.
        OpenGLRenderer(const OpenGLRenderer&) = delete;
        OpenGLRenderer& operator=(const OpenGLRenderer&) = delete;

        OpenGLRenderer(OpenGLRenderer&&) = delete;
        OpenGLRenderer& operator=(OpenGLRenderer&&) = delete;

        // Must be called after the OpenGL context has been created
        // and GLAD has been initialized.
        bool initialize();

        void clear(const Color& color) override;

        void drawRectangle(
            const Rectangle& rectangle,
            const Color& color
        ) override;

    private:
        GLuint m_program = 0;
        GLuint m_vao = 0;
        GLuint m_vbo = 0;

        GLint m_colorUniform = -1;

        bool initializeShaders();

        void destroyResources();

        bool updateRectangleGeometry(const Rectangle& rectangle);
    };

} // namespace SDLGameEngine