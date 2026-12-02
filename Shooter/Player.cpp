#include "Player.h"

#include <algorithm>
#include <cmath>

namespace Shooter {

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


    void Player::update(
        float deltaTime,
        const SDLGameEngine::InputState& input
    ) {

        if (deltaTime <= 0.0f) {
            return;
        }

        float directionX = 0.0f;
        float directionY = 0.0f;

        if (input.moveLeft != input.moveRight) {
            directionX = input.moveLeft ? -1.0f : 1.0f;
        }

        if (input.moveUp != input.moveDown) {
            directionY = input.moveUp ? -1.0f : 1.0f;
        }

        const float directionLength = std::sqrt(
            directionX * directionX +
            directionY * directionY
        );

        if (directionLength > 0.0f) {
            directionX /= directionLength;
            directionY /= directionLength;
        }

        m_x += directionX * movementSpeed * deltaTime;
        m_y += directionY * movementSpeed * deltaTime;

        const float maxX =
            std::max(0.0f, m_windowWidth - shipWidth);

        const float maxY =
            std::max(0.0f, m_windowHeight - shipHeight);

        m_x = std::clamp(m_x, 0.0f, maxX);
        m_y = std::clamp(m_y, 0.0f, maxY);

        if (directionX < 0.0f) {
            setDirection(Direction::Left);
        }
        else if (directionX > 0.0f) {
            setDirection(Direction::Right);
        }
        else {
            setDirection(Direction::Idle);
        }

        updateAnimation(deltaTime);
    }


    void Player::setPosition(float x, float y) noexcept {

        const float maxX =
            std::max(0.0f, m_windowWidth - shipWidth);

        const float maxY =
            std::max(0.0f, m_windowHeight - shipHeight);

        m_x = std::clamp(x, 0.0f, maxX);
        m_y = std::clamp(y, 0.0f, maxY);
    }


    void Player::setDirection(Direction direction) {

        if (m_direction == direction) {
            return;
        }

        m_direction = direction;

        switch (m_direction) {

        case Direction::Left:
            m_animation.play(
                0,
                3,
                frameDuration,
                false
            );
            break;

        case Direction::Idle:
            m_animation.play(
                3,
                1,
                frameDuration,
                false
            );
            break;

        case Direction::Right:
            m_animation.play(
                4,
                3,
                frameDuration,
                false
            );
            break;
        }
    }


    void Player::updateAnimation(float deltaTime) {

        if (m_direction == Direction::Idle ||
            m_animation.isFinished()) {

            return;
        }

        m_animation.update(deltaTime);
    }


    void Player::render(
        SDLGameEngine::Renderer& renderer
    ) const {

        const SDLGameEngine::Rectangle source = {
            static_cast<float>(
                m_animation.getCurrentFrame()
            ) * shipWidth,
            0.0f,
            shipWidth,
            shipHeight
        };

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