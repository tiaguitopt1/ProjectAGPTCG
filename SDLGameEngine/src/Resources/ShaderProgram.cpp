#include "ShaderProgram.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <cstddef>
#include <cstdint>
#include <string>

namespace SDLGameEngine {

    namespace {

        bool logShaderCompileFailure(GLuint shader, const std::string& filename)
        {
            GLint success = GL_FALSE;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (success == GL_TRUE) {
                return false;
            }

            GLint logLength = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

            if (logLength > 0) {
                std::string log(static_cast<std::size_t>(logLength), '\0');
                GLsizei actualLength = 0;

                glGetShaderInfoLog(
                    shader,
                    logLength,
                    &actualLength,
                    log.data()
                );

                if (actualLength >= 0) {
                    log.resize(static_cast<std::size_t>(actualLength));
                }

                SDL_Log(
                    "Shader compilation failed for '%s':\n%s",
                    filename.c_str(),
                    log.c_str()
                );
            }
            else {
                SDL_Log(
                    "Shader compilation failed for '%s'. No info log available.",
                    filename.c_str()
                );
            }

            return true;
        }


        bool logProgramLinkFailure(GLuint program, const std::string& programName)
        {
            GLint success = GL_FALSE;
            glGetProgramiv(program, GL_LINK_STATUS, &success);

            if (success == GL_TRUE) {
                return false;
            }

            GLint logLength = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);

            if (logLength > 0) {
                std::string log(static_cast<std::size_t>(logLength), '\0');
                GLsizei actualLength = 0;

                glGetProgramInfoLog(
                    program,
                    logLength,
                    &actualLength,
                    log.data()
                );

                if (actualLength >= 0) {
                    log.resize(static_cast<std::size_t>(actualLength));
                }

                SDL_Log(
                    "Shader program linking failed for '%s':\n%s",
                    programName.c_str(),
                    log.c_str()
                );
            }
            else {
                SDL_Log(
                    "Shader program linking failed for '%s'. No info log available.",
                    programName.c_str()
                );
            }

            return true;
        }

    } // namespace


    Shader::~Shader()
    {
        if (m_id != 0) {
            const GLuint shaderId = static_cast<GLuint>(m_id);
            glDeleteShader(shaderId);
            m_id = 0;
        }
    }


    bool Shader::compile(
        const std::string& source,
        unsigned int shaderType,
        const std::string& filename
    )
    {
        if (source.empty()) {
            SDL_Log("Cannot compile empty shader source: '%s'.", filename.c_str());
            return false;
        }

        if (m_id != 0) {
            SDL_Log("Shader '%s' has already been compiled.", filename.c_str());
            return true;
        }

        const GLuint shader = glCreateShader(static_cast<GLenum>(shaderType));

        if (shader == 0) {
            SDL_Log("Failed to create shader '%s'.", filename.c_str());
            return false;
        }

        const char* sourcePointer = source.c_str();
        glShaderSource(shader, 1, &sourcePointer, nullptr);
        glCompileShader(shader);

        if (logShaderCompileFailure(shader, filename)) {
            glDeleteShader(shader);
            return false;
        }

        m_id = static_cast<std::uint32_t>(shader);
        SDL_Log("ResourceManager: compiled and cached shader '%s'.", filename.c_str());
        return true;
    }


    ShaderProgram::~ShaderProgram()
    {
        if (m_id != 0) {
            const GLuint programId = static_cast<GLuint>(m_id);
            glDeleteProgram(programId);
            m_id = 0;
        }
    }


    bool ShaderProgram::link(
        const Shader& vertexShader,
        const Shader& fragmentShader,
        const std::string& programName
    )
    {
        if (m_id != 0) {
            return true;
        }

        if (vertexShader.m_id == 0 || fragmentShader.m_id == 0) {
            SDL_Log(
                "Cannot link shader program '%s': one or more shader stages are invalid.",
                programName.c_str()
            );
            return false;
        }

        const GLuint program = glCreateProgram();

        if (program == 0) {
            SDL_Log("Failed to create shader program '%s'.", programName.c_str());
            return false;
        }

        glAttachShader(program, static_cast<GLuint>(vertexShader.m_id));
        glAttachShader(program, static_cast<GLuint>(fragmentShader.m_id));
        glLinkProgram(program);

        if (logProgramLinkFailure(program, programName)) {
            glDeleteProgram(program);
            return false;
        }

        // The linked program no longer needs the shader stages attached.
        // ResourceManager keeps the compiled stages cached for other programs.
        glDetachShader(program, static_cast<GLuint>(vertexShader.m_id));
        glDetachShader(program, static_cast<GLuint>(fragmentShader.m_id));

        m_id = static_cast<std::uint32_t>(program);
        SDL_Log("ResourceManager: linked and cached shader program '%s'.", programName.c_str());
        return true;
    }

} // namespace SDLGameEngine
