#include "SDLGameEngine/Engine.h"

int main() {
    SDLGameEngine::Engine engine;

    SDLGameEngine::EngineConfig config;
    config.title = "Platformer";
    // Default teal background: {0.2f, 0.3f, 0.3f, 1.0f}

    if (!engine.initialize(config)) {
        return -1;
    }

    engine.run([](SDLGameEngine::Renderer& renderer) {
        // Draw a red rectangle
        SDLGameEngine::Rectangle rect;
        rect.x = 300.0f;
        rect.y = 200.0f;
        rect.width = 200.0f;
        rect.height = 100.0f;

        SDLGameEngine::Color color;
        color.r = 1.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 1.0f;

        renderer.drawRectangle(rect, color);
    });

    return 0;
}