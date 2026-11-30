
#include "PlatformerLevel.h"

namespace Platformer {

    void PlatformerLevel::update(float /*deltaTime*/) {
        // Platformer gameplay updates will go here.
    }


    void PlatformerLevel::render(
        SDLGameEngine::Renderer& renderer
    ) {
        // Draw the red rectangle.
        SDLGameEngine::Rectangle rectangle;

        rectangle.x = 300.0f;
        rectangle.y = 200.0f;
        rectangle.width = 200.0f;
        rectangle.height = 100.0f;

        SDLGameEngine::Color color;

        color.r = 1.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 1.0f;

        renderer.drawRectangle(rectangle, color);
    }

} // namespace Platformer
