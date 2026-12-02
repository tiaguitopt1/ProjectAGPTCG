#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Texture.h"
#include "ShaderProgram.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

namespace SDLGameEngine {

    namespace {

        std::string normalizeShaderName(const std::string& shaderName)
        {
            return std::filesystem::path(shaderName)
                .lexically_normal()
                .generic_string();
        }


        std::string readShaderSource(const std::string& normalizedName)
        {
            const std::filesystem::path relativePath(normalizedName);

            // Shader resources are always resolved below the executable's
            // shaders directory. Absolute paths and parent traversal are
            // rejected so callers cannot accidentally escape that directory.
            if (relativePath.empty() ||
                relativePath.is_absolute() ||
                *relativePath.begin() == "..") {

                SDL_Log(
                    "ResourceManager: invalid shader path '%s'.",
                    normalizedName.c_str()
                );
                return {};
            }

            const char* basePath = SDL_GetBasePath();

            if (basePath == nullptr) {
                SDL_Log(
                    "ResourceManager: failed to get executable path: %s",
                    SDL_GetError()
                );
                return {};
            }

            const std::filesystem::path fullPath =
                std::filesystem::path(basePath) / "shaders" / relativePath;

            std::ifstream file(fullPath, std::ios::in | std::ios::binary);

            if (!file.is_open()) {
                SDL_Log(
                    "ResourceManager: failed to open shader file '%s'.",
                    fullPath.string().c_str()
                );
                return {};
            }

            std::stringstream buffer;
            buffer << file.rdbuf();

            if (file.bad()) {
                SDL_Log(
                    "ResourceManager: error while reading shader file '%s'.",
                    fullPath.string().c_str()
                );
                return {};
            }

            return buffer.str();
        }

    } // namespace


    // ------------------------------------------------------------
    // Constructor / Destructor
    // ------------------------------------------------------------

    ResourceManager::ResourceManager() = default;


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
        // SDL3 manages this pointer internally. Do NOT call SDL_free().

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
        m_textures.emplace(assetName, std::move(texture));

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
    // Get resource counts
    // ------------------------------------------------------------

    std::size_t ResourceManager::getTextureCount() const noexcept
    {
        return m_textures.size();
    }


    std::size_t ResourceManager::getShaderCount() const noexcept
    {
        return m_vertexShaders.size() + m_fragmentShaders.size();
    }


    std::size_t ResourceManager::getShaderProgramCount() const noexcept
    {
        return m_shaderPrograms.size();
    }


    // ------------------------------------------------------------
    // Load / reuse a compiled shader stage
    // ------------------------------------------------------------

    Shader* ResourceManager::loadShader(
        const std::string& shaderName,
        unsigned int shaderType,
        ShaderMap& cache
    )
    {
        if (shaderName.empty()) {
            SDL_Log("ResourceManager: shader filename cannot be empty.");
            return nullptr;
        }

        const std::string normalizedName = normalizeShaderName(shaderName);
        const auto existing = cache.find(normalizedName);

        if (existing != cache.end()) {
            SDL_Log(
                "ResourceManager: reusing cached shader '%s'.",
                normalizedName.c_str()
            );
            return existing->second.get();
        }

        // Read a shader file only when it is first requested.
        const std::string source = readShaderSource(normalizedName);

        if (source.empty()) {
            SDL_Log(
                "ResourceManager: shader source '%s' is empty or unavailable.",
                normalizedName.c_str()
            );
            return nullptr;
        }

        auto shader = std::make_unique<Shader>();

        if (!shader->compile(source, shaderType, normalizedName)) {
            return nullptr;
        }

        Shader* loadedShader = shader.get();
        cache.emplace(normalizedName, std::move(shader));
        return loadedShader;
    }


    // ------------------------------------------------------------
    // Load / reuse a linked shader program
    // ------------------------------------------------------------

    ShaderProgram* ResourceManager::loadShaderProgram(
        const std::string& vertexShaderName,
        const std::string& fragmentShaderName
    )
    {
        if (vertexShaderName.empty() || fragmentShaderName.empty()) {
            SDL_Log("ResourceManager: shader program filenames cannot be empty.");
            return nullptr;
        }

        const std::string vertexKey = normalizeShaderName(vertexShaderName);
        const std::string fragmentKey = normalizeShaderName(fragmentShaderName);

        // Newline is an unambiguous separator because it cannot occur in a
        // normal filesystem filename. Both names are normalized first.
        const std::string programKey = vertexKey + '\n' + fragmentKey;
        const auto existing = m_shaderPrograms.find(programKey);

        if (existing != m_shaderPrograms.end()) {
            SDL_Log(
                "ResourceManager: reusing cached shader program '%s' + '%s'.",
                vertexKey.c_str(),
                fragmentKey.c_str()
            );
            return existing->second.get();
        }

        Shader* vertexShader = loadShader(
            vertexKey,
            GL_VERTEX_SHADER,
            m_vertexShaders
        );

        if (vertexShader == nullptr) {
            return nullptr;
        }

        Shader* fragmentShader = loadShader(
            fragmentKey,
            GL_FRAGMENT_SHADER,
            m_fragmentShaders
        );

        if (fragmentShader == nullptr) {
            return nullptr;
        }

        auto program = std::make_unique<ShaderProgram>();
        const std::string programName = vertexKey + " + " + fragmentKey;

        if (!program->link(*vertexShader, *fragmentShader, programName)) {
            return nullptr;
        }

        ShaderProgram* loadedProgram = program.get();
        m_shaderPrograms.emplace(programKey, std::move(program));
        return loadedProgram;
    }


    // ------------------------------------------------------------
    // Clear all cached resources
    // ------------------------------------------------------------

    void ResourceManager::clear() noexcept
    {
        // Programs are deleted before their compiled shader stages.
        // All of these OpenGL resources must be released before the context.
        m_shaderPrograms.clear();
        m_vertexShaders.clear();
        m_fragmentShaders.clear();
        m_textures.clear();
    }

} // namespace SDLGameEngine
