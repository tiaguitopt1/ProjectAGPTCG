#include "Player.h"

#include <algorithm>
#include <cmath>

namespace Shooter {

    // ============================================================
    // CONSTRUCTOR
    // ============================================================

    Player::Player(
        const SDLGameEngine::Texture& texture,
        int windowWidth,
        int windowHeight
    )
        : m_texture(texture),
        m_windowWidth(static_cast<float>(windowWidth)),
        m_windowHeight(static_cast<float>(windowHeight)),
        m_x(
            (static_cast<float>(windowWidth) - shipWidth) / 2.0f
        ),
        m_y(
            static_cast<float>(windowHeight) -
            shipHeight -
            bottomMargin
        )
    {
    }


    // ============================================================
    // UPDATE
    // ============================================================

    void Player::update(
        float deltaTime,
        const SDLGameEngine::InputState& input
    ) {

        if (deltaTime <= 0.0f) {
            return;
        }

        // --------------------------------------------------------
        // Determine horizontal and vertical direction
        // --------------------------------------------------------

        float directionX = 0.0f;
        float directionY = 0.0f;

        // Horizontal movement.
        // Pressing both left and right cancels horizontal movement.
        if (input.moveLeft != input.moveRight) {

            directionX = input.moveLeft ? -1.0f : 1.0f;
        }

        // Vertical movement.
        // Pressing both up and down cancels vertical movement.
        if (input.moveUp != input.moveDown) {

            directionY = input.moveUp ? -1.0f : 1.0f;
        }

        // --------------------------------------------------------
        // Normalize movement direction
        // --------------------------------------------------------

        const float directionLength = std::sqrt(
            directionX * directionX +
            directionY * directionY
        );

        if (directionLength > 0.0f) {

            directionX /= directionLength;
            directionY /= directionLength;
        }

        // --------------------------------------------------------
        // Apply movement
        // --------------------------------------------------------

        m_x += directionX * movementSpeed * deltaTime;
        m_y += directionY * movementSpeed * deltaTime;

        // --------------------------------------------------------
        // Keep ship inside the window
        // --------------------------------------------------------

        const float maxX =
            std::max(0.0f, m_windowWidth - shipWidth);

        const float maxY =
            std::max(0.0f, m_windowHeight - shipHeight);

        m_x = std::clamp(
            m_x,
            0.0f,
            maxX
        );

        m_y = std::clamp(
            m_y,
            0.0f,
            maxY
        );

        // --------------------------------------------------------
        // Determine ship animation
        // --------------------------------------------------------

        if (directionX < 0.0f) {
            setDirection(Direction::Left);
        }
        else if (directionX > 0.0f) {
            setDirection(Direction::Right);
        }
        else {
            // Neutral animation when moving vertically or standing still.
            setDirection(Direction::Idle);
        }

        // --------------------------------------------------------
        // Update directional animation
        // --------------------------------------------------------

        updateAnimation(deltaTime);
    }


    // ============================================================
    // SET POSITION
    // ============================================================

    void Player::setPosition(float x, float y) noexcept {

        const float maxX =
            std::max(0.0f, m_windowWidth - shipWidth);

        const float maxY =
            std::max(0.0f, m_windowHeight - shipHeight);

        m_x = std::clamp(x, 0.0f, maxX);
        m_y = std::clamp(y, 0.0f, maxY);
    }


    // ============================================================
    // SET DIRECTION
    // ============================================================

    void Player::setDirection(Direction direction) {

        if (m_direction == direction) {
            return;
        }

        m_direction = direction;

        // Reset animation timer when changing direction.
        m_frameTime = 0.0f;

        switch (m_direction) {

        case Direction::Left:
            m_currentFrame = 0;
            break;

        case Direction::Idle:
            m_currentFrame = 3;
            break;

        case Direction::Right:
            m_currentFrame = 4;
            break;
        }
    }


    // ============================================================
    // ANIMATION
    // ============================================================

    void Player::updateAnimation(float deltaTime) {

        if (m_direction == Direction::Idle) {
            return;
        }

        // Once the last frame is reached, keep it displayed.
        if (m_direction == Direction::Left && m_currentFrame >= 2) {
            return;
        }

        if (m_direction == Direction::Right && m_currentFrame >= 6) {
            return;
        }

        m_frameTime += deltaTime;

        while (m_frameTime >= frameDuration) {

            m_frameTime -= frameDuration;

            if (m_direction == Direction::Left) {

                // Play frames 0 -> 1 -> 2, then hold frame 2.
                if (m_currentFrame < 2) {
                    ++m_currentFrame;
                }
            }
            else if (m_direction == Direction::Right) {

                // Play frames 4 -> 5 -> 6, then hold frame 6.
                if (m_currentFrame < 6) {
                    ++m_currentFrame;
                }
            }
        }
    }


    // ============================================================
    // RENDER
    // ============================================================

    void Player::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        // Select the current 64x64 frame from Ship1.bmp.
        const SDLGameEngine::Rectangle source = {
            static_cast<float>(m_currentFrame) * shipWidth,
            0.0f,
            shipWidth,
            shipHeight
        };

        // Destination position on the game window.
        const SDLGameEngine::Rectangle destination = {
            m_x,
            m_y,
            shipWidth,
            shipHeight
        };

        renderer.drawTexture(
            m_texture,
            source,
            destination
        );
    }

} // namespace Shooter