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

    OpenGLRenderer::OpenGLRenderer(ResourceManager& resourceManager)
        : m_resourceManager(resourceManager)
    {
    }


    OpenGLRenderer::~OpenGLRenderer()
    {
        // OpenGL resources must be released while the context is still alive.
        destroyResources();
    }


    bool OpenGLRenderer::initialize(int width, int height)
    {
        if (width <= 0 || height <= 0)
        {
            SDL_Log("Cannot initialize renderer with an invalid window size.");
            return false;
        }

        // Use logical window dimensions for the game's pixel coordinates.
        // The Engine handles the OpenGL viewport using the drawable size.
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

        // The projection stays the same, while the model matrix changes for each draw call.
        glUseProgram(m_program);

        glUniformMatrix4fv(
            m_projectionUniform,
            1,
            GL_FALSE,
            glm::value_ptr(m_projection)
        );

        glUniform1i(m_textureUniform, 0);

        glUseProgram(0);

        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA
        );

        return true;
    }


    bool OpenGLRenderer::initializeShaders()
    {
        // ResourceManager compiles and caches shaders and linked programs.
        m_shaderProgram = m_resourceManager.loadShaderProgram(
            "basic.vert",
            "basic.frag"
        );

        if (m_shaderProgram == nullptr || m_shaderProgram->m_id == 0)
        {
            SDL_Log("Failed to load the cached basic shader program.");
            return false;
        }

        // ResourceManager owns the program. The renderer only borrows its handle.
        m_program = static_cast<GLuint>(m_shaderProgram->m_id);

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

        // A centered unit quad is transformed for each sprite.
        // UV coordinates are updated to select the required sprite-sheet region.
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

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            2,
            GL_FLOAT,
            GL_FALSE,
            4 * sizeof(float),
            nullptr
        );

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

        // The shader program belongs to ResourceManager, so the renderer must not delete it.
        m_shaderProgram = nullptr;
        m_program = 0;

        m_colorUniform = -1;
        m_textureUniform = -1;
        m_useTextureUniform = -1;
        m_projectionUniform = -1;
        m_modelUniform = -1;
    }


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

        // The quad is centered at its local origin. The model matrix handles its position, rotation and size.
        const float vertices[24] =
        {
            -0.5f, -0.5f, u0, v0,
             0.5f, -0.5f, u1, v0,
            -0.5f,  0.5f, u0, v1,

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


    void OpenGLRenderer::setModelMatrix(
        const Rectangle& destination,
        float rotationRadians
    )
    {
        const float centerX = destination.x + destination.width * 0.5f;
        const float centerY = destination.y + destination.height * 0.5f;

        glm::mat4 model(1.0f);

        // Apply scale, then rotation, then translation.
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

        // Convert source pixel coordinates into normalized UV coordinates.
        // The half-texel offset avoids sampling neighbouring sprites with GL_LINEAR filtering.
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

        glUseProgram(m_program);

        setModelMatrix(destination, rotationRadians);

        glUniform1i(m_useTextureUniform, GL_TRUE);

        glUniform4f(
            m_colorUniform,
            1.0f,
            1.0f,
            1.0f,
            1.0f
        );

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

        glBindVertexArray(m_vao);

        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );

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

}