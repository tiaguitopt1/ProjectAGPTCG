#include "SDLGameEngine/Engine.h"

int main() {
    SDLGameEngine::Engine engine;

    SDLGameEngine::EngineConfig config;
    config.title = "Shooter - Xenon 2000";
    config.bgColor[0] = 0.1f;
    config.bgColor[1] = 0.15f;
    config.bgColor[2] = 0.25f;
    config.bgColor[3] = 1.0f;

    if (!engine.initialize(config)) {
        return -1;
    }

    engine.run([](SDLGameEngine::Renderer& renderer) {
        // Draw a yellow rectangle
        SDLGameEngine::Rectangle rect;
        rect.x = 300.0f;
        rect.y = 200.0f;
        rect.width = 200.0f;
        rect.height = 100.0f;

        SDLGameEngine::Color color;
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 0.0f;
        color.a = 1.0f;

        renderer.drawRectangle(rect, color);
    });

    return 0;
}