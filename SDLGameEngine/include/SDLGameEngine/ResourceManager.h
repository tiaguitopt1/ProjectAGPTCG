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

        // ResourceManager exclusively owns its textures and shaders.
        // Copying or moving it would invalidate resources held by the engine.

        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        ResourceManager(ResourceManager&&) = delete;
        ResourceManager& operator=(ResourceManager&&) = delete;

        // Load a texture or reuse an existing one.
        // Returns nullptr if loading fails.

        Texture* loadTexture(const std::string& assetName);

        // Get an already loaded texture.

        Texture* getTexture(const std::string& assetName);

        const Texture* getTexture(const std::string& assetName) const;

        // Check whether a texture is already loaded.

        bool hasTexture(const std::string& assetName) const;

        // Return the number of loaded textures.

        std::size_t getTextureCount() const noexcept;

        // Return the number of compiled vertex and fragment shaders.

        std::size_t getShaderCount() const noexcept;

        // Return the number of linked shader programs.

        std::size_t getShaderProgramCount() const noexcept;

        // Release all loaded resources.
        // Must be called while the OpenGL context is alive.
        // The Engine performs this during shutdown automatically.

        void clear() noexcept;


    private:

        friend class OpenGLRenderer;

        using ShaderMap = std::unordered_map<
            std::string,
            std::unique_ptr<Shader>
        >;

        // Renderer-only access: shader objects and linked programs remain
        // implementation details of the engine, not part of the game API.
        ShaderProgram* loadShaderProgram(
            const std::string& vertexShaderName,
            const std::string& fragmentShaderName
        );

        Shader* loadShader(
            const std::string& shaderName,
            unsigned int shaderType,
            ShaderMap& cache
        );

        // Associates an asset name with its Texture.
        // ResourceManager owns each Texture through unique_ptr.

        std::unordered_map<
            std::string,
            std::unique_ptr<Texture>
        > m_textures;

        // Compiled shaders are cached separately by stage and filename.
        // This allows different programs to reuse the same compiled file.

        ShaderMap m_vertexShaders;
        ShaderMap m_fragmentShaders;

        // Linked programs are cached by their vertex/fragment filename pair.

        std::unordered_map<
            std::string,
            std::unique_ptr<ShaderProgram>
        > m_shaderPrograms;

    };

} // namespace SDLGameEngine
