#include "ShooterGame.h"
#include "ShooterLevel.h"

#include "SDLGameEngine/ResourceManager.h"
#include "SDLGameEngine/Texture.h"

#include <iostream>
#include <memory>
#include <stdexcept>

namespace Shooter {

    SDLGameEngine::EngineConfig ShooterGame::config() const {

        SDLGameEngine::EngineConfig config;

        config.title = "Shooter - Xenon 2000";
        config.width = windowWidth;
        config.height = windowHeight;

        config.bgColor[0] = 0.05f;
        config.bgColor[1] = 0.05f;
        config.bgColor[2] = 0.1f;
        config.bgColor[3] = 1.0f;

        return config;
    }


    void ShooterGame::setup(SDLGameEngine::Engine& engine) {

        SDLGameEngine::ResourceManager& resources =
            engine.getResourceManager();

        // --------------------------------------------------------
        // Load background
        // --------------------------------------------------------

        m_background = resources.loadTexture("galaxy2.bmp");

        if (m_background == nullptr) {
            throw std::runtime_error(
                "Failed to load galaxy2.bmp!"
            );
        }

        // --------------------------------------------------------
        // Load Blocks texture atlas
        // --------------------------------------------------------

        m_blocks = resources.loadTexture("Blocks.bmp");

        if (m_blocks == nullptr) {
            throw std::runtime_error(
                "Failed to load Blocks.bmp!"
            );
        }

        std::cout << "Blocks atlas loaded: "
            << m_blocks->getWidth()
            << " x "
            << m_blocks->getHeight()
            << std::endl;

        // --------------------------------------------------------
        // Load player spaceship
        // --------------------------------------------------------

        m_ship = resources.loadTexture("Ship1.bmp");

        if (m_ship == nullptr) {
            throw std::runtime_error(
                "Failed to load Ship1.bmp!"
            );
        }

        std::cout << "Player ship texture loaded: "
            << m_ship->getWidth()
            << " x "
            << m_ship->getHeight()
            << std::endl;

        // --------------------------------------------------------
        // Load player projectile
        // --------------------------------------------------------

        m_projectile = resources.loadTexture("missile.bmp");

        if (m_projectile == nullptr) {
            throw std::runtime_error(
                "Failed to load missile.bmp!"
            );
        }

        // --------------------------------------------------------
        // Load Loner enemy
        // --------------------------------------------------------

        m_loner = resources.loadTexture("LonerA.bmp");

        if (m_loner == nullptr) {
            throw std::runtime_error(
                "Failed to load LonerA.bmp!"
            );
        }

        std::cout << "Loner texture loaded: "
            << m_loner->getWidth()
            << " x "
            << m_loner->getHeight()
            << std::endl;

        // --------------------------------------------------------
        // Load enemy projectile
        // --------------------------------------------------------

        m_enemyProjectile =
            resources.loadTexture("EnWeap6.bmp");

        if (m_enemyProjectile == nullptr) {
            throw std::runtime_error(
                "Failed to load EnWeap6.bmp!"
            );
        }

        std::cout << "Enemy projectile texture loaded: "
            << m_enemyProjectile->getWidth()
            << " x "
            << m_enemyProjectile->getHeight()
            << std::endl;

        // --------------------------------------------------------
        // Load Rusher enemy
        // --------------------------------------------------------

        m_rusher = resources.loadTexture("rusher.bmp");

        if (m_rusher == nullptr) {
            throw std::runtime_error(
                "Failed to load rusher.bmp!"
            );
        }

        std::cout << "Rusher texture loaded: "
            << m_rusher->getWidth()
            << " x "
            << m_rusher->getHeight()
            << std::endl;

        // --------------------------------------------------------
        // Load explosion animation
        // --------------------------------------------------------

        m_explosion = resources.loadTexture("explode64.bmp");

        if (m_explosion == nullptr) {
            throw std::runtime_error(
                "Failed to load explode64.bmp!"
            );
        }

        std::cout << "Explosion texture loaded: "
            << m_explosion->getWidth()
            << " x "
            << m_explosion->getHeight()
            << std::endl;
    }


    std::unique_ptr<SDLGameEngine::Level>
        ShooterGame::create_first_level() {

        if (m_background == nullptr ||
            m_blocks == nullptr ||
            m_ship == nullptr ||
            m_projectile == nullptr ||
            m_loner == nullptr ||
            m_enemyProjectile == nullptr ||
            m_rusher == nullptr ||
            m_explosion == nullptr) {

            throw std::runtime_error(
                "Shooter resources were not loaded before creating the level."
            );
        }

        return std::make_unique<ShooterLevel>(
            *m_background,
            *m_blocks,
            *m_ship,
            *m_projectile,
            *m_loner,
            *m_enemyProjectile,
            *m_rusher,
            *m_explosion,
            windowWidth,
            windowHeight
        );
    }

} // namespace Shooter


// Each game executable provides its own factory implementation.
namespace SDLGameEngine {

    std::unique_ptr<Game> create_game() {
        return std::make_unique<Shooter::ShooterGame>();
    }

} // namespace SDLGameEngine