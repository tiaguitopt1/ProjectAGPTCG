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

        // Draw a selected region of a texture.
        //
        // source:      Region inside the original image, in pixels.
        // destination: Position and size on the game window, in pixels.
        virtual void drawTexture(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination
        ) = 0;
    };

} // namespace SDLGameEngine