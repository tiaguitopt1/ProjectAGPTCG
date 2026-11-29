#pragma once

namespace SDLGameEngine {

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

    // Initialize renderer resources (must be called after OpenGL context is created)
    virtual bool initialize() = 0;

    virtual void clear(const Color& color) = 0;

    virtual void drawRectangle(
        const Rectangle& rectangle,
        const Color& color
    ) = 0;
};

} // namespace SDLGameEngine