
#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Texture.h"

#include <SDL3/SDL.h>

#include <memory>
#include <string>

namespace SDLGameEngine {

    // ------------------------------------------------------------
    // Constructor
    // ------------------------------------------------------------

    ResourceManager::ResourceManager() = default;


    // ------------------------------------------------------------
    // Destructor
    // ------------------------------------------------------------

    ResourceManager::~ResourceManager()
    {
        clear();
    }


    // ------------------------------------------------------------
    // Load texture
    // ------------------------------------------------------------

    Texture* ResourceManager::loadTexture(const std::string& assetName)
    {
        if (assetName.empty()) {
            SDL_Log("ResourceManager: asset name cannot be empty.");
            return nullptr;
        }


        // Check whether the texture is already loaded.

        const auto existing = m_textures.find(assetName);

        if (existing != m_textures.end()) {

            SDL_Log(
                "ResourceManager: reusing cached texture '%s'.",
                assetName.c_str()
            );

            return existing->second.get();
        }


        // Get executable directory.
        // SDL3 manages this pointer internally.
        // Do NOT call SDL_free().

        const char* basePath = SDL_GetBasePath();

        if (basePath == nullptr) {

            SDL_Log(
                "ResourceManager: failed to get executable path: %s",
                SDL_GetError()
            );

            return nullptr;
        }


        // Construct full asset path.

        const std::string fullPath =
            std::string(basePath) + "assets/" + assetName;


        // Create and load the texture.

        auto texture = std::make_unique<Texture>();

        if (!texture->loadBMP(fullPath.c_str())) {

            SDL_Log(
                "ResourceManager: failed to load texture '%s'.",
                assetName.c_str()
            );

            return nullptr;
        }


        // Transfer ownership to the ResourceManager.

        Texture* loadedTexture = texture.get();

        m_textures.emplace(
            assetName,
            std::move(texture)
        );


        SDL_Log(
            "ResourceManager: cached texture '%s'.",
            assetName.c_str()
        );

        return loadedTexture;
    }


    // ------------------------------------------------------------
    // Get an already loaded texture
    // ------------------------------------------------------------

    Texture* ResourceManager::getTexture(const std::string& assetName)
    {
        const auto it = m_textures.find(assetName);

        if (it == m_textures.end()) {
            return nullptr;
        }

        return it->second.get();
    }


    const Texture* ResourceManager::getTexture(
        const std::string& assetName
    ) const
    {
        const auto it = m_textures.find(assetName);

        if (it == m_textures.end()) {
            return nullptr;
        }

        return it->second.get();
    }


    // ------------------------------------------------------------
    // Check if texture exists
    // ------------------------------------------------------------

    bool ResourceManager::hasTexture(const std::string& assetName) const
    {
        return m_textures.find(assetName) != m_textures.end();
    }


    // ------------------------------------------------------------
    // Get texture count
    // ------------------------------------------------------------

    std::size_t ResourceManager::getTextureCount() const noexcept
    {
        return m_textures.size();
    }


    // ------------------------------------------------------------
    // Clear all loaded resources
    // ------------------------------------------------------------

    void ResourceManager::clear() noexcept
    {
        m_textures.clear();
    }

} // namespace SDLGameEngine
