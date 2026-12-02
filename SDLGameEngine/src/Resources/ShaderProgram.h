#pragma once

#include <cstdint>
#include <string>

namespace SDLGameEngine {

    class ResourceManager;
    class OpenGLRenderer;
    class ShaderProgram;

    // A compiled shader stage. ResourceManager owns and caches these by filename and type.
    class Shader final {
    public:
        Shader() = default;
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        Shader(Shader&&) = delete;
        Shader& operator=(Shader&&) = delete;

    private:
        friend class ResourceManager;
        friend class ShaderProgram;

        bool compile(
            const std::string& source,
            unsigned int shaderType,
            const std::string& filename
        );

        std::uint32_t m_id = 0;
    };


    // ResourceManager owns the linked program. The renderer only uses it while the Engine is running.
    class ShaderProgram final {
    public:
        ShaderProgram() = default;
        ~ShaderProgram();

        ShaderProgram(const ShaderProgram&) = delete;
        ShaderProgram& operator=(const ShaderProgram&) = delete;

        ShaderProgram(ShaderProgram&&) = delete;
        ShaderProgram& operator=(ShaderProgram&&) = delete;

    private:
        friend class ResourceManager;
        friend class OpenGLRenderer;

        bool link(
            const Shader& vertexShader,
            const Shader& fragmentShader,
            const std::string& programName
        );

        std::uint32_t m_id = 0;
    };

}