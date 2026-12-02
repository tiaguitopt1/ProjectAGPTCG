#pragma once

#include <cstdint>
#include <string>

namespace SDLGameEngine {

    class ResourceManager;
    class OpenGLRenderer;
    class ShaderProgram;

    // A compiled OpenGL shader stage. This class is private to the engine.
    // ResourceManager owns instances and caches them by filename and stage.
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


    // A linked OpenGL program. ResourceManager owns and caches it; the
    // renderer only borrows its handle while the Engine is running.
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

} // namespace SDLGameEngine
