
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

namespace SDLGameEngine {

    class Texture;

    class ResourceManager {
    public:

        ResourceManager();

        ~ResourceManager();


        // ResourceManager exclusively owns its textures.

        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        ResourceManager(ResourceManager&&) = delete;
        ResourceManager& operator=(ResourceManager&&) = delete;


        // Load a texture or reuse an existing one.
        // Returns nullptr if loading fails.

        Texture* loadTexture(const std::string& assetName);


        // Get an already loaded texture.

        Texture* getTexture(const std::string& assetName);

        const Texture* getTexture(
            const std::string& assetName
        ) const;


        // Check whether a texture is already loaded.

        bool hasTexture(const std::string& assetName) const;


        // Return the number of loaded textures.

        std::size_t getTextureCount() const noexcept;


        // Release all loaded textures.
        // Must be called while the OpenGL context is alive.

        void clear() noexcept;


    private:

        // Associates an asset name with its Texture.
        // ResourceManager owns each Texture through unique_ptr.

        std::unordered_map<
            std::string,
            std::unique_ptr<Texture>
        > m_textures;

    };

} // namespace SDLGameEngine
