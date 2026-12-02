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

        // Call after creating the graphics context.
        virtual bool initialize(int width, int height) = 0;

        virtual void clear(const Color& color) = 0;

        virtual void drawRectangle(
            const Rectangle& rectangle,
            const Color& color,
            float rotationRadians = 0.0f
        ) = 0;

        // Source uses image pixels, destination uses window pixels.
        // Rotation is applied around the destination's center.
        virtual void drawTexture(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination,
            float rotationRadians = 0.0f
        ) = 0;
    };

}