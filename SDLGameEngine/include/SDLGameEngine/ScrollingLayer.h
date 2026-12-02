#pragma once

#include "SDLGameEngine/Renderer.h"

#include <cstddef>
#include <vector>

namespace SDLGameEngine {

    class Texture;

    class ScrollingLayer {
    public:

        // All measurements are in pixels.
        // Speed is measured in pixels per second.
        ScrollingLayer(
            float viewportHeight,
            float speed,
            float spacing = 80.0f
        );


        // ResourceManager keeps ownership of the texture.
        bool addSprite(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination
        );


        // Spacers create empty sections between scenery elements.
        // They scroll and recycle like normal sprites.
        bool addSpacer(
            float y,
            float height
        );


        // Repositions sprites and spacers when they leave the viewport.
        void update(float deltaTime);


        void render(Renderer& renderer) const;


        // Does not include invisible spacers.
        std::size_t getSpriteCount() const noexcept;


        // Returns sprite destinations in insertion order, excluding spacers.
        std::vector<Rectangle> getSpriteDestinations() const;


    private:

        struct Sprite {
            const Texture* texture = nullptr;

            Rectangle source;
            Rectangle destination;

            bool isSpacer = false;
        };


        std::vector<Sprite> m_sprites;

        float m_viewportHeight = 0.0f;
        float m_speed = 0.0f;
        float m_spacing = 80.0f;
    };

}