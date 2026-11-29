#include "OpenGLRenderer.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <fstream>
#include <sstream>
#include <string>

namespace SDLGameEngine {

    // ------------------------------------------------------------
    // Shader file loading
    // ------------------------------------------------------------

    static std::string readShaderFile(const char* filename)
    {
        // SDL3 manages the memory returned by SDL_GetBasePath().
        // Do NOT call SDL_free() on this pointer.

        const char* basePath = SDL_GetBasePath();

        if (basePath == nullptr)
        {
            SDL_Log(
                "Failed to get executable base path: %s",
                SDL_GetError()
            );

            return "";
        }

        // SDL_GetBasePath() already includes the trailing separator.
        // Shader files are located in:
        // <executable directory>/shaders/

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

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (success == GL_TRUE)
        {
            return true;
        }

        GLint logLength = 0;

        glGetShaderiv(
            shader,
            GL_INFO_LOG_LENGTH,
            &logLength
        );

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

            SDL_Log(
                "Shader compilation failed:\n%s",
                log.c_str()
            );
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

        glGetProgramiv(
            program,
            GL_LINK_STATUS,
            &success
        );

        if (success == GL_TRUE)
        {
            return true;
        }

        GLint logLength = 0;

        glGetProgramiv(
            program,
            GL_INFO_LOG_LENGTH,
            &logLength
        );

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

            SDL_Log(
                "Shader program linking failed:\n%s",
                log.c_str()
            );
        }
        else
        {
            SDL_Log("Shader program linking failed. No info log available.");
        }

        return false;
    }


    // ------------------------------------------------------------
    // Constructor / Destructor
    // ------------------------------------------------------------

    OpenGLRenderer::OpenGLRenderer() = default;


    OpenGLRenderer::~OpenGLRenderer()
    {
        // OpenGL resources must be destroyed while the OpenGL
        // context is still alive.

        destroyResources();
    }


    // ------------------------------------------------------------
    // Renderer initialization
    // ------------------------------------------------------------

    bool OpenGLRenderer::initialize()
    {
        return initializeShaders();
    }


    // ------------------------------------------------------------
    // Shader initialization
    // ------------------------------------------------------------

    bool OpenGLRenderer::initializeShaders()
    {
        // Load external shader files.
        // They are copied next to each game executable.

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

        // The linked program no longer needs the individual shaders.

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        m_program = program;


        // --------------------------------------------------------
        // Get uniform location
        // --------------------------------------------------------

        m_colorUniform = glGetUniformLocation(
            m_program,
            "u_color"
        );

        if (m_colorUniform == -1)
        {
            SDL_Log("Failed to find uniform 'u_color'.");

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

        glBindBuffer(
            GL_ARRAY_BUFFER,
            m_vbo
        );

        // Six vertices, each containing two floats (x, y).
        // This represents two triangles forming one rectangle.

        glBufferData(
            GL_ARRAY_BUFFER,
            6 * 2 * sizeof(float),
            nullptr,
            GL_DYNAMIC_DRAW
        );

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            2,
            GL_FLOAT,
            GL_FALSE,
            2 * sizeof(float),
            nullptr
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
    // Update rectangle geometry
    // ------------------------------------------------------------

    bool OpenGLRenderer::updateRectangleGeometry(
        const Rectangle& rectangle
    )
    {
        if (m_vbo == 0)
        {
            return false;
        }

        // Get the current OpenGL viewport dimensions.

        GLint viewport[4] = { 0, 0, 0, 0 };

        glGetIntegerv(
            GL_VIEWPORT,
            viewport
        );

        const float windowWidth =
            static_cast<float>(viewport[2]);

        const float windowHeight =
            static_cast<float>(viewport[3]);

        // Prevent division by zero when the window is minimized.

        if (windowWidth <= 0.0f || windowHeight <= 0.0f)
        {
            return false;
        }

        // Ignore rectangles without a visible area.

        if (rectangle.width <= 0.0f || rectangle.height <= 0.0f)
        {
            return false;
        }


        // --------------------------------------------------------
        // Convert pixel coordinates to OpenGL NDC coordinates.
        // Origin: top-left of the window.
        // --------------------------------------------------------

        const float x1 = rectangle.x;
        const float y1 = rectangle.y;

        const float x2 = rectangle.x + rectangle.width;
        const float y2 = rectangle.y + rectangle.height;


        const float ndcX1 =
            (2.0f * x1 / windowWidth) - 1.0f;

        const float ndcY1 =
            1.0f - (2.0f * y1 / windowHeight);

        const float ndcX2 =
            (2.0f * x2 / windowWidth) - 1.0f;

        const float ndcY2 =
            1.0f - (2.0f * y2 / windowHeight);


        // Six vertices forming two triangles.
        //
        // Top-left       Top-right
        //      +-----------+
        //      |         / |
        //      |       /   |
        //      |     /     |
        //      +-----------+
        // Bottom-left   Bottom-right

        const float vertices[12] =
        {
            ndcX1, ndcY1,  // Top-left
            ndcX2, ndcY1,  // Top-right
            ndcX1, ndcY2,  // Bottom-left

            ndcX1, ndcY2,  // Bottom-left
            ndcX2, ndcY1,  // Top-right
            ndcX2, ndcY2   // Bottom-right
        };


        // Update the vertex buffer.

        glBindBuffer(
            GL_ARRAY_BUFFER,
            m_vbo
        );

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
    // Draw rectangle
    // ------------------------------------------------------------

    void OpenGLRenderer::drawRectangle(
        const Rectangle& rectangle,
        const Color& color
    )
    {
        // Make sure the renderer has been initialized.

        if (m_program == 0 ||
            m_vao == 0 ||
            m_vbo == 0 ||
            m_colorUniform == -1)
        {
            return;
        }

        // Update vertex data.

        if (!updateRectangleGeometry(rectangle))
        {
            return;
        }


        // Activate shader program.

        glUseProgram(m_program);

        // Pass rectangle colour to fragment shader.

        glUniform4f(
            m_colorUniform,
            color.r,
            color.g,
            color.b,
            color.a
        );

        // Draw the two triangles.

        glBindVertexArray(m_vao);

        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );

        // Restore bindings.

        glBindVertexArray(0);
        glUseProgram(0);
    }

} // namespace SDLGameEngine