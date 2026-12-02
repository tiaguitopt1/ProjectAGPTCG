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

        // Initialize renderer resources for the logical window size.
        // Must be called after the graphics context has been created.
        virtual bool initialize(int width, int height) = 0;

        // Clear the screen with a solid color.
        virtual void clear(const Color& color) = 0;

        // Draw a solid rectangle.
        // rotationRadians is applied around the rectangle's center.
        virtual void drawRectangle(
            const Rectangle& rectangle,
            const Color& color,
            float rotationRadians = 0.0f
        ) = 0;

        // Draw a selected region of a texture.
        //
        // source:      Region inside the original image, in pixels.
        // destination: Position and size on the game window, in pixels.
        // rotationRadians: Rotation around the destination's center.
        virtual void drawTexture(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination,
            float rotationRadians = 0.0f
        ) = 0;
    };

} // namespace SDLGameEngine
