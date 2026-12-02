#pragma once

namespace SDLGameEngine {

    class SpriteAnimation final {
    public:

        SpriteAnimation() noexcept = default;

        SpriteAnimation(
            int firstFrame,
            int frameCount,
            float frameDuration,
            bool looping
        );

        // Start or restart an animation.
        void play(
            int firstFrame,
            int frameCount,
            float frameDuration,
            bool looping
        );

        // Advance the animation according to elapsed time.
        void update(float deltaTime) noexcept;

        // Return the sprite-sheet frame to render.
        int getCurrentFrame() const noexcept;

        // True when a one-shot animation has finished.
        bool isFinished() const noexcept {
            return m_finished;
        }

    private:

        int m_firstFrame = 0;
        int m_frameCount = 1;

        float m_frameDuration = 0.1f;
        float m_elapsedTime = 0.0f;

        int m_currentFrame = 0;

        bool m_looping = false;
        bool m_finished = false;
    };

} // namespace SDLGameEngine