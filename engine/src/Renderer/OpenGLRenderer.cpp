
#include "OpenGLRenderer.h"

#include "SDLGameEngine/Texture.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <fstream>
#include <sstream>
#include <string>
#include <cstddef>

namespace SDLGameEngine {

    // ------------------------------------------------------------
    // Shader file loading
    // ------------------------------------------------------------

    static std::string readShaderFile(const char* filename)
    {
        const char* basePath = SDL_GetBasePath();

        if (basePath == nullptr)
        {
            SDL_Log(
                "Failed to get executable base path: %s",
                SDL_GetError()
            );

            return "";
        }

        const std::string fullPath =
            std::string(basePath) + "shaders/" + filename;

        std::ifstream file(fullPath, std::ios::in | std::ios::binary);

        if (!file.is_open())
        {
            SDL_Log(
                "Failed to open shader file: %s",
                fullPath.c_str()
            );

            return "";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        if (file.bad())
        {
            SDL_Log(
                "Error while reading shader file: %s",
                fullPath.c_str()
            );

            return "";
        }

        return buffer.str();
    }


    // ------------------------------------------------------------
    // Shader compilation error checking
    // ------------------------------------------------------------

    static bool checkShaderCompile(GLuint shader)
    {
        GLint success = GL_FALSE;

        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (success == GL_TRUE)
        {
            return true;
        }

        GLint logLength = 0;

        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

        if (logLength > 0)
        {
            std::string log(
                static_cast<size_t>(logLength),
                '\0'
            );

            GLsizei actualLength = 0;

            glGetShaderInfoLog(
                shader,
                logLength,
                &actualLength,
                log.data()
            );

            if (actualLength >= 0)
            {
                log.resize(static_cast<size_t>(actualLength));
            }

            SDL_Log("Shader compilation failed:\n%s", log.c_str());
        }
        else
        {
            SDL_Log("Shader compilation failed. No info log available.");
        }

        return false;
    }


    // ------------------------------------------------------------
    // Shader program linking error checking
    // ------------------------------------------------------------

    static bool checkProgramLink(GLuint program)
    {
        GLint success = GL_FALSE;

        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (success == GL_TRUE)
        {
            return true;
        }

        GLint logLength = 0;

        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);

        if (logLength > 0)
        {
            std::string log(
                static_cast<size_t>(logLength),
                '\0'
            );

            GLsizei actualLength = 0;

            glGetProgramInfoLog(
                program,
                logLength,
                &actualLength,
                log.data()
            );

            if (actualLength >= 0)
            {
                log.resize(static_cast<size_t>(actualLength));
            }

            SDL_Log("Program linking failed:\n%s", log.c_str());
        }
        else
        {
            SDL_Log("Program linking failed. No info log available.");
        }

        return false;
    }


    // ------------------------------------------------------------
    // Constructor / Destructor
    // ------------------------------------------------------------

    OpenGLRenderer::OpenGLRenderer() = default;


    OpenGLRenderer::~OpenGLRenderer()
    {
        // OpenGL resources must be destroyed while the context
        // is still alive.

        destroyResources();
    }


    // ------------------------------------------------------------
    // Renderer initialization
    // ------------------------------------------------------------

    bool OpenGLRenderer::initialize()
    {
        if (!initializeShaders())
        {
            return false;
        }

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
        const std::string vertexSource =
            readShaderFile("basic.vert");

        const std::string fragmentSource =
            readShaderFile("basic.frag");


        if (vertexSource.empty())
        {
            SDL_Log("Vertex shader source is empty.");
            return false;
        }

        if (fragmentSource.empty())
        {
            SDL_Log("Fragment shader source is empty.");
            return false;
        }


        // --------------------------------------------------------
        // Create vertex shader
        // --------------------------------------------------------

        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

        if (vertexShader == 0)
        {
            SDL_Log("Failed to create vertex shader.");
            return false;
        }

        const char* vertexSourcePtr = vertexSource.c_str();

        glShaderSource(
            vertexShader,
            1,
            &vertexSourcePtr,
            nullptr
        );

        glCompileShader(vertexShader);

        if (!checkShaderCompile(vertexShader))
        {
            glDeleteShader(vertexShader);
            return false;
        }


        // --------------------------------------------------------
        // Create fragment shader
        // --------------------------------------------------------

        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

        if (fragmentShader == 0)
        {
            SDL_Log("Failed to create fragment shader.");

            glDeleteShader(vertexShader);

            return false;
        }

        const char* fragmentSourcePtr = fragmentSource.c_str();

        glShaderSource(
            fragmentShader,
            1,
            &fragmentSourcePtr,
            nullptr
        );

        glCompileShader(fragmentShader);

        if (!checkShaderCompile(fragmentShader))
        {
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return false;
        }


        // --------------------------------------------------------
        // Create and link shader program
        // --------------------------------------------------------

        const GLuint program = glCreateProgram();

        if (program == 0)
        {
            SDL_Log("Failed to create OpenGL shader program.");

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return false;
        }

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);

        glLinkProgram(program);

        if (!checkProgramLink(program))
        {
            glDeleteProgram(program);

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return false;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        m_program = program;


        // --------------------------------------------------------
        // Get uniform locations
        // --------------------------------------------------------

        m_colorUniform = glGetUniformLocation(
            m_program,
            "u_color"
        );

        m_textureUniform = glGetUniformLocation(
            m_program,
            "u_texture"
        );

        m_useTextureUniform = glGetUniformLocation(
            m_program,
            "u_useTexture"
        );

        if (m_colorUniform == -1 ||
            m_textureUniform == -1 ||
            m_useTextureUniform == -1)
        {
            SDL_Log("Failed to find one or more shader uniforms.");

            destroyResources();

            return false;
        }


        // --------------------------------------------------------
        // Configure texture sampler
        // --------------------------------------------------------

        glUseProgram(m_program);

        glUniform1i(m_textureUniform, 0);

        glUseProgram(0);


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


        // Six vertices.
        // Each vertex has four floats:
        //
        // x, y = position
        // u, v = texture coordinates

        glBufferData(
            GL_ARRAY_BUFFER,
            6 * 4 * sizeof(float),
            nullptr,
            GL_DYNAMIC_DRAW
        );


        // Attribute 0: position (x, y).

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

        if (m_program != 0)
        {
            glDeleteProgram(m_program);
            m_program = 0;
        }

        m_colorUniform = -1;
        m_textureUniform = -1;
        m_useTextureUniform = -1;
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
    // Update geometry and texture coordinates
    // ------------------------------------------------------------

    bool OpenGLRenderer::updateGeometry(
        const Rectangle& destination,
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


        // Get current OpenGL viewport dimensions.

        GLint viewport[4] = { 0, 0, 0, 0 };

        glGetIntegerv(GL_VIEWPORT, viewport);

        const float windowWidth =
            static_cast<float>(viewport[2]);

        const float windowHeight =
            static_cast<float>(viewport[3]);


        if (windowWidth <= 0.0f || windowHeight <= 0.0f)
        {
            return false;
        }

        if (destination.width <= 0.0f ||
            destination.height <= 0.0f)
        {
            return false;
        }


        // --------------------------------------------------------
        // Convert destination pixel coordinates to NDC.
        // Origin: top-left of the window.
        // --------------------------------------------------------

        const float x1 = destination.x;
        const float y1 = destination.y;

        const float x2 = destination.x + destination.width;
        const float y2 = destination.y + destination.height;


        const float ndcX1 =
            (2.0f * x1 / windowWidth) - 1.0f;

        const float ndcY1 =
            1.0f - (2.0f * y1 / windowHeight);

        const float ndcX2 =
            (2.0f * x2 / windowWidth) - 1.0f;

        const float ndcY2 =
            1.0f - (2.0f * y2 / windowHeight);


        // --------------------------------------------------------
        // Create two triangles.
        //
        // Each vertex contains:
        // position X, position Y, texture U, texture V.
        // --------------------------------------------------------

        const float vertices[24] =
        {
            // Triangle 1

            ndcX1, ndcY1, u0, v0,
            ndcX2, ndcY1, u1, v0,
            ndcX1, ndcY2, u0, v1,

            // Triangle 2

            ndcX1, ndcY2, u0, v1,
            ndcX2, ndcY1, u1, v0,
            ndcX2, ndcY2, u1, v1
        };


        // Upload vertex data to the VBO.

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
    // Draw solid rectangle
    // ------------------------------------------------------------

    void OpenGLRenderer::drawRectangle(
        const Rectangle& rectangle,
        const Color& color
    )
    {
        if (m_program == 0 ||
            m_vao == 0 ||
            m_vbo == 0)
        {
            return;
        }


        // The UV values are ignored when u_useTexture is false.

        if (!updateGeometry(
            rectangle,
            0.0f, 0.0f,
            1.0f, 1.0f))
        {
            return;
        }


        glUseProgram(m_program);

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
        const Rectangle& destination
    )
    {
        if (m_program == 0 ||
            m_vao == 0 ||
            m_vbo == 0)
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
        //
        // Source coordinates use a top-left origin.
        //
        // Half-texel correction:
        // Sample from the center of the first and last pixels,
        // instead of sampling exactly on the region boundaries.
        //
        // This helps prevent GL_LINEAR from sampling pixels
        // belonging to neighboring sprites in the atlas.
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


        // Update destination geometry and selected UV region.

        if (!updateGeometry(
            destination,
            u0, v0,
            u1, v1))
        {
            return;
        }


        // --------------------------------------------------------
        // Configure shader
        // --------------------------------------------------------

        glUseProgram(m_program);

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
