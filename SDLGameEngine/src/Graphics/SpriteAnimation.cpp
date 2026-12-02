#include "SDLGameEngine/SpriteAnimation.h"

#include <stdexcept>

namespace SDLGameEngine {

    SpriteAnimation::SpriteAnimation(
        int firstFrame,
        int frameCount,
        float frameDuration,
        bool looping
    ) {
        play(
            firstFrame,
            frameCount,
            frameDuration,
            looping
        );
    }


    void SpriteAnimation::play(
        int firstFrame,
        int frameCount,
        float frameDuration,
        bool looping
    ) {

        if (firstFrame < 0 ||
            frameCount <= 0 ||
            frameDuration <= 0.0f) {

            throw std::invalid_argument(
                "Invalid SpriteAnimation configuration."
            );
        }

        m_firstFrame = firstFrame;
        m_frameCount = frameCount;

        m_frameDuration = frameDuration;
        m_elapsedTime = 0.0f;

        m_currentFrame = 0;

        m_looping = looping;
        m_finished = false;
    }


    void SpriteAnimation::update(float deltaTime) noexcept {

        if (deltaTime <= 0.0f || m_finished) {
            return;
        }

        m_elapsedTime += deltaTime;

        while (m_elapsedTime >= m_frameDuration) {

            m_elapsedTime -= m_frameDuration;

            if (m_looping) {

                m_currentFrame =
                    (m_currentFrame + 1) % m_frameCount;
            }
            else {

                if (m_currentFrame < m_frameCount - 1) {
                    ++m_currentFrame;
                }
                else {

                    // Keep the last frame visible.
                    m_finished = true;
                    m_elapsedTime = 0.0f;
                    break;
                }
            }
        }
    }


    int SpriteAnimation::getCurrentFrame() const noexcept {

        return m_firstFrame + m_currentFrame;
    }

} // namespace SDLGameEngine