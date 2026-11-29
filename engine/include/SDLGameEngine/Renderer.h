
#pragma once

namespace SDLGameEngine {

    class Texture;

    struct Color {
        float r, g, b, a;
    };

    struct Rectangle {
        float x, y;
        float width, height;
    };

    class Renderer {
    public:
        virtual ~Renderer() = default;

        // Initialize renderer resources.
        // Must be called after the OpenGL context is created.
        virtual bool initialize() = 0;

        // Clear the screen with a solid color.
        virtual void clear(const Color& color) = 0;

        // Draw a solid rectangle.
        virtual void drawRectangle(
            const Rectangle& rectangle,
            const Color& color
        ) = 0;

        // Draw an image texture inside a destination rectangle.
        virtual void drawTexture(
            const Texture& texture,
            const Rectangle& destination
        ) = 0;
    };

} // namespace SDLGameEngine
