#pragma once

#include "SDLGameEngine/Renderer.h"

#include <glad/glad.h>
#include <glm/glm.hpp>

namespace SDLGameEngine {

    class ResourceManager;
    class ShaderProgram;

    class OpenGLRenderer final : public Renderer {
    public:
        explicit OpenGLRenderer(ResourceManager& resourceManager);

        ~OpenGLRenderer() override;

        // OpenGL resources must not be copied or moved.
        OpenGLRenderer(const OpenGLRenderer&) = delete;
        OpenGLRenderer& operator=(const OpenGLRenderer&) = delete;

        OpenGLRenderer(OpenGLRenderer&&) = delete;
        OpenGLRenderer& operator=(OpenGLRenderer&&) = delete;

        // Must be called after the OpenGL context and GLAD
        // have been initialized. Width and height are logical
        // game-window coordinates, with the origin at top-left.
        bool initialize(int width, int height) override;

        void clear(const Color& color) override;

        void drawRectangle(
            const Rectangle& rectangle,
            const Color& color,
            float rotationRadians = 0.0f
        ) override;

        // Draw a selected region of a texture.
        void drawTexture(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination,
            float rotationRadians = 0.0f
        ) override;

    private:
        ResourceManager& m_resourceManager;
        ShaderProgram* m_shaderProgram = nullptr;

        // Non-owning OpenGL handle borrowed from ResourceManager.
        GLuint m_program = 0;
        GLuint m_vao = 0;
        GLuint m_vbo = 0;

        GLint m_colorUniform = -1;
        GLint m_textureUniform = -1;
        GLint m_useTextureUniform = -1;
        GLint m_projectionUniform = -1;
        GLint m_modelUniform = -1;

        glm::mat4 m_projection{ 1.0f };

        bool initializeShaders();

        void destroyResources();

        // Uploads a centered unit quad and the selected texture UVs.
        bool updateGeometry(
            float u0,
            float v0,
            float u1,
            float v1
        );

        // Builds T * R * S and sends the model matrix to the shader.
        void setModelMatrix(
            const Rectangle& destination,
            float rotationRadians
        );
    };

} // namespace SDLGameEngine
