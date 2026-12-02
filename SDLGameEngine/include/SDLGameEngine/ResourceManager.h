#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

namespace SDLGameEngine {

    class Texture;
    class Shader;
    class ShaderProgram;
    class OpenGLRenderer;

    class ResourceManager {
    public:
        ResourceManager();

        ~ResourceManager();

        // The manager owns the cached resources, so copying and moving are disabled.
        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        ResourceManager(ResourceManager&&) = delete;
        ResourceManager& operator=(ResourceManager&&) = delete;

        // Returns nullptr if the texture cannot be loaded.
        Texture* loadTexture(const std::string& assetName);

        Texture* getTexture(const std::string& assetName);

        const Texture* getTexture(const std::string& assetName) const;

        bool hasTexture(const std::string& assetName) const;

        std::size_t getTextureCount() const noexcept;

        std::size_t getShaderCount() const noexcept;

        std::size_t getShaderProgramCount() const noexcept;

        // The OpenGL context must still be alive when resources are released.
        // The Engine calls this automatically during shutdown.
        void clear() noexcept;

    private:
        friend class OpenGLRenderer;

        using ShaderMap = std::unordered_map<
            std::string,
            std::unique_ptr<Shader>
        >;

        // Shader programs are only used internally by the renderer.
        ShaderProgram* loadShaderProgram(
            const std::string& vertexShaderName,
            const std::string& fragmentShaderName
        );

        Shader* loadShader(
            const std::string& shaderName,
            unsigned int shaderType,
            ShaderMap& cache
        );

        std::unordered_map<
            std::string,
            std::unique_ptr<Texture>
        > m_textures;

        // Separate caches allow different programs to reuse compiled shaders.
        ShaderMap m_vertexShaders;
        ShaderMap m_fragmentShaders;

        // Programs are cached by their vertex and fragment shader names.
        std::unordered_map<
            std::string,
            std::unique_ptr<ShaderProgram>
        > m_shaderPrograms;
    };

}