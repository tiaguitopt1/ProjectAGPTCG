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

            // Shader files must stay inside the executable's shaders folder.
            // Absolute paths and parent directory traversal are not allowed.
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

    }


    ResourceManager::ResourceManager() = default;


    ResourceManager::~ResourceManager()
    {
        clear();
    }


    Texture* ResourceManager::loadTexture(const std::string& assetName)
    {
        if (assetName.empty()) {
            SDL_Log("ResourceManager: asset name cannot be empty.");
            return nullptr;
        }

        const auto existing = m_textures.find(assetName);

        if (existing != m_textures.end()) {
            SDL_Log(
                "ResourceManager: reusing cached texture '%s'.",
                assetName.c_str()
            );
            return existing->second.get();
        }

        const char* basePath = SDL_GetBasePath();

        if (basePath == nullptr) {
            SDL_Log(
                "ResourceManager: failed to get executable path: %s",
                SDL_GetError()
            );
            return nullptr;
        }

        // SDL manages this pointer, so it must not be freed by the caller.
        const std::string fullPath =
            std::string(basePath) + "assets/" + assetName;

        auto texture = std::make_unique<Texture>();

        if (!texture->loadBMP(fullPath.c_str())) {
            SDL_Log(
                "ResourceManager: failed to load texture '%s'.",
                assetName.c_str()
            );
            return nullptr;
        }

        Texture* loadedTexture = texture.get();
        m_textures.emplace(assetName, std::move(texture));

        SDL_Log(
            "ResourceManager: cached texture '%s'.",
            assetName.c_str()
        );

        return loadedTexture;
    }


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


    bool ResourceManager::hasTexture(const std::string& assetName) const
    {
        return m_textures.find(assetName) != m_textures.end();
    }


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

        // The newline separates the two normalized filenames in the cache key.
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


    void ResourceManager::clear() noexcept
    {
        // Delete programs before their shaders, and release everything
        // while the OpenGL context is still alive.
        m_shaderPrograms.clear();
        m_vertexShaders.clear();
        m_fragmentShaders.clear();
        m_textures.clear();
    }

}