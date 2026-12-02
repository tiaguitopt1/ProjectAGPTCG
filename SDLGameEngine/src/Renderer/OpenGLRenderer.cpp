#include "OpenGLRenderer.h"

#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Texture.h"
#include "Resources/ShaderProgram.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cstddef>

namespace SDLGameEngine {

    // Constructor / Destructor
    // ------------------------------------------------------------

    OpenGLRenderer::OpenGLRenderer(ResourceManager& resourceManager)
        : m_resourceManager(resourceManager)
    {
    }


    OpenGLRenderer::~OpenGLRenderer()
    {
        // OpenGL resources must be destroyed while the context
        // is still alive.
        destroyResources();
    }


    // ------------------------------------------------------------
    // Renderer initialization
    // ------------------------------------------------------------

    bool OpenGLRenderer::initialize(int width, int height)
    {
        if (width <= 0 || height <= 0)
        {
            SDL_Log("Cannot initialize renderer with an invalid window size.");
            return false;
        }

        // SDL reports logical window dimensions separately from the
        // drawable pixel dimensions. Engine sets the OpenGL viewport
        // using the drawable size; this projection keeps the game's
        // existing pixel-coordinate system (e.g. 800 x 600).
        m_projection = glm::ortho(
            0.0f,
            static_cast<float>(width),
            static_cast<float>(height),
            0.0f,
            -1.0f,
            1.0f
        );

        if (!initializeShaders())
        {
            return false;
        }

        // Send the projection matrix once. The model matrix changes
        // for every draw call.
        glUseProgram(m_program);

        glUniformMatrix4fv(
            m_projectionUniform,
            1,
            GL_FALSE,
            glm::value_ptr(m_projection)
        );

        glUniform1i(m_textureUniform, 0);

        glUseProgram(0);

        // Enable transparency blending.
        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA
        );

        return true;
    }


    // ------------------------------------------------------------
    // Shader initialization
    // ------------------------------------------------------------

    bool OpenGLRenderer::initializeShaders()
    {
        // ResourceManager reads and compiles each shader file once, then
        // reuses the linked program whenever the same pair is requested.
        m_shaderProgram = m_resourceManager.loadShaderProgram(
            "basic.vert",
            "basic.frag"
        );

        if (m_shaderProgram == nullptr || m_shaderProgram->m_id == 0)
        {
            SDL_Log("Failed to load the cached basic shader program.");
            return false;
        }

        // The program handle is borrowed. ResourceManager owns its lifetime.
        m_program = static_cast<GLuint>(m_shaderProgram->m_id);

        // --------------------------------------------------------
        // Get uniform locations
        // --------------------------------------------------------

        m_colorUniform = glGetUniformLocation(m_program, "u_color");
        m_textureUniform = glGetUniformLocation(m_program, "u_texture");
        m_useTextureUniform = glGetUniformLocation(m_program, "u_useTexture");
        m_projectionUniform = glGetUniformLocation(m_program, "u_projection");
        m_modelUniform = glGetUniformLocation(m_program, "u_model");

        if (m_colorUniform == -1 ||
            m_textureUniform == -1 ||
            m_useTextureUniform == -1 ||
            m_projectionUniform == -1 ||
            m_modelUniform == -1)
        {
            SDL_Log("Failed to find one or more shader uniforms.");
            destroyResources();
            return false;
        }

        // --------------------------------------------------------
        // Create VAO and VBO
        // --------------------------------------------------------

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);

        if (m_vao == 0 || m_vbo == 0)
        {
            SDL_Log("Failed to create OpenGL VAO or VBO.");
            destroyResources();
            return false;
        }

        glBindVertexArray(m_vao);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

        // Six vertices form a centered unit quad. Destination position
        // and size are supplied through the model matrix. UV coordinates
        // are updated for each selected sprite-sheet frame.
        const float initialVertices[24] =
        {
            -0.5f, -0.5f, 0.0f, 0.0f,
             0.5f, -0.5f, 1.0f, 0.0f,
            -0.5f,  0.5f, 0.0f, 1.0f,

            -0.5f,  0.5f, 0.0f, 1.0f,
             0.5f, -0.5f, 1.0f, 0.0f,
             0.5f,  0.5f, 1.0f, 1.0f
        };

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(initialVertices),
            initialVertices,
            GL_DYNAMIC_DRAW
        );

        // Attribute 0: local-space position (x, y).
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            2,
            GL_FLOAT,
            GL_FALSE,
            4 * sizeof(float),
            nullptr
        );

        // Attribute 1: texture coordinates (u, v).
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(
            1,
            2,
            GL_FLOAT,
            GL_FALSE,
            4 * sizeof(float),
            reinterpret_cast<void*>(2 * sizeof(float))
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        SDL_Log("OpenGLRenderer initialized successfully.");
        return true;
    }


    // ------------------------------------------------------------
    // OpenGL resource cleanup
    // ------------------------------------------------------------

    void OpenGLRenderer::destroyResources()
    {
        if (m_vbo != 0)
        {
            glDeleteBuffers(1, &m_vbo);
            m_vbo = 0;
        }

        if (m_vao != 0)
        {
            glDeleteVertexArrays(1, &m_vao);
            m_vao = 0;
        }

        // The shader program is owned by ResourceManager. The renderer
        // only borrows its handle and must never delete it directly.
        m_shaderProgram = nullptr;
        m_program = 0;

        m_colorUniform = -1;
        m_textureUniform = -1;
        m_useTextureUniform = -1;
        m_projectionUniform = -1;
        m_modelUniform = -1;
    }


    // ------------------------------------------------------------
    // Clear screen
    // ------------------------------------------------------------

    void OpenGLRenderer::clear(const Color& color)
    {
        glClearColor(
            color.r,
            color.g,
            color.b,
            color.a
        );

        glClear(GL_COLOR_BUFFER_BIT);
    }


    // ------------------------------------------------------------
    // Update quad geometry and selected texture coordinates
    // ------------------------------------------------------------

    bool OpenGLRenderer::updateGeometry(
        float u0,
        float v0,
        float u1,
        float v1
    )
    {
        if (m_vbo == 0)
        {
            return false;
        }

        // The quad is centered at its local origin. Translation, rotation
        // and scaling are performed by u_model in the vertex shader.
        const float vertices[24] =
        {
            // Triangle 1
            -0.5f, -0.5f, u0, v0,
             0.5f, -0.5f, u1, v0,
            -0.5f,  0.5f, u0, v1,

            // Triangle 2
            -0.5f,  0.5f, u0, v1,
             0.5f, -0.5f, u1, v0,
             0.5f,  0.5f, u1, v1
        };

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            sizeof(vertices),
            vertices
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        return true;
    }


    // ------------------------------------------------------------
    // Build and upload the model matrix
    // ------------------------------------------------------------

    void OpenGLRenderer::setModelMatrix(
        const Rectangle& destination,
        float rotationRadians
    )
    {
        const float centerX = destination.x + destination.width * 0.5f;
        const float centerY = destination.y + destination.height * 0.5f;

        glm::mat4 model(1.0f);

        // Matrix order: T * R * S.
        // The unit quad is first scaled, then rotated around its center,
        // and finally translated to its destination position.
        model = glm::translate(
            model,
            glm::vec3(centerX, centerY, 0.0f)
        );

        model = glm::rotate(
            model,
            rotationRadians,
            glm::vec3(0.0f, 0.0f, 1.0f)
        );

        model = glm::scale(
            model,
            glm::vec3(destination.width, destination.height, 1.0f)
        );

        glUniformMatrix4fv(
            m_modelUniform,
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );
    }


    // ------------------------------------------------------------
    // Draw solid rectangle
    // ------------------------------------------------------------

    void OpenGLRenderer::drawRectangle(
        const Rectangle& rectangle,
        const Color& color,
        float rotationRadians
    )
    {
        if (m_program == 0 ||
            m_vao == 0 ||
            m_vbo == 0 ||
            rectangle.width <= 0.0f ||
            rectangle.height <= 0.0f)
        {
            return;
        }

        // UV values are ignored when u_useTexture is false.
        if (!updateGeometry(0.0f, 0.0f, 1.0f, 1.0f))
        {
            return;
        }

        glUseProgram(m_program);

        setModelMatrix(rectangle, rotationRadians);

        glUniform1i(m_useTextureUniform, GL_FALSE);

        glUniform4f(
            m_colorUniform,
            color.r,
            color.g,
            color.b,
            color.a
        );

        glBindVertexArray(m_vao);

        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );

        glBindVertexArray(0);
        glUseProgram(0);
    }


    // ------------------------------------------------------------
    // Draw selected texture region
    // ------------------------------------------------------------

    void OpenGLRenderer::drawTexture(
        const Texture& texture,
        const Rectangle& source,
        const Rectangle& destination,
        float rotationRadians
    )
    {
        if (m_program == 0 ||
            m_vao == 0 ||
            m_vbo == 0 ||
            destination.width <= 0.0f ||
            destination.height <= 0.0f)
        {
            return;
        }

        // --------------------------------------------------------
        // Validate texture
        // --------------------------------------------------------

        if (!texture.isValid())
        {
            SDL_Log("Cannot draw an invalid texture.");
            return;
        }

        const int textureWidth = texture.getWidth();
        const int textureHeight = texture.getHeight();

        if (textureWidth <= 0 || textureHeight <= 0)
        {
            SDL_Log("Cannot draw a texture with invalid dimensions.");
            return;
        }

        // --------------------------------------------------------
        // Validate source rectangle
        // --------------------------------------------------------

        if (source.x < 0.0f ||
            source.y < 0.0f ||
            source.width < 1.0f ||
            source.height < 1.0f ||
            source.x + source.width > textureWidth ||
            source.y + source.height > textureHeight)
        {
            SDL_Log(
                "Source rectangle is outside the texture boundaries."
            );
            return;
        }

        // --------------------------------------------------------
        // Convert source pixel coordinates to normalized UVs.
        // Source coordinates use a top-left origin. Half-texel correction
        // avoids sampling neighboring sprites with GL_LINEAR filtering.
        // --------------------------------------------------------

        const float u0 =
            (source.x + 0.5f) /
            static_cast<float>(textureWidth);

        const float v0 =
            (source.y + 0.5f) /
            static_cast<float>(textureHeight);

        const float u1 =
            (source.x + source.width - 0.5f) /
            static_cast<float>(textureWidth);

        const float v1 =
            (source.y + source.height - 0.5f) /
            static_cast<float>(textureHeight);

        if (!updateGeometry(u0, v0, u1, v1))
        {
            return;
        }

        // --------------------------------------------------------
        // Configure shader and this sprite's model matrix
        // --------------------------------------------------------

        glUseProgram(m_program);

        setModelMatrix(destination, rotationRadians);

        glUniform1i(m_useTextureUniform, GL_TRUE);

        // White tint preserves original texture colors.
        glUniform4f(
            m_colorUniform,
            1.0f,
            1.0f,
            1.0f,
            1.0f
        );

        // --------------------------------------------------------
        // Bind texture
        // --------------------------------------------------------

        GLint previousActiveTexture = GL_TEXTURE0;

        glGetIntegerv(
            GL_ACTIVE_TEXTURE,
            &previousActiveTexture
        );

        glActiveTexture(GL_TEXTURE0);

        GLint previousTextureBinding = 0;

        glGetIntegerv(
            GL_TEXTURE_BINDING_2D,
            &previousTextureBinding
        );

        glBindTexture(
            GL_TEXTURE_2D,
            static_cast<GLuint>(texture.m_id)
        );

        // --------------------------------------------------------
        // Draw textured rectangle
        // --------------------------------------------------------

        glBindVertexArray(m_vao);

        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );

        // --------------------------------------------------------
        // Restore OpenGL bindings
        // --------------------------------------------------------

        glBindVertexArray(0);

        glBindTexture(
            GL_TEXTURE_2D,
            static_cast<GLuint>(previousTextureBinding)
        );

        glActiveTexture(
            static_cast<GLenum>(previousActiveTexture)
        );

        glUseProgram(0);
    }

} // namespace SDLGameEngine
