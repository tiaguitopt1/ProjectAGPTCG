
#pragma once

#include "SDLGameEngine/Renderer.h"

#include <cstddef>
#include <vector>

namespace SDLGameEngine {

    class Texture;

    class ScrollingLayer {
    public:

        // viewportHeight: height of the game window in pixels.
        // speed: movement speed in pixels per second.
        // spacing: default distance between recycled elements.

        ScrollingLayer(
            float viewportHeight,
            float speed,
            float spacing = 80.0f
        );


        // Add a sprite to this scrolling layer.
        // Texture ownership remains with the ResourceManager.
        // Returns false if the sprite parameters are invalid.

        bool addSprite(
            const Texture& texture,
            const Rectangle& source,
            const Rectangle& destination
        );


        // Add an invisible vertical section to the scrolling layer.
        // Useful for creating empty spaces between scenery formations.
        // The section moves and recycles just like a normal element.

        bool addSpacer(
            float y,
            float height
        );


        // Update every element using Delta Time.
        // Sprites and spacers are repositioned after leaving the viewport.

        void update(float deltaTime);


        // Draw every visible sprite in this layer.

        void render(Renderer& renderer) const;


        // Return the number of actual sprites, excluding spacers.

        std::size_t getSpriteCount() const noexcept;


        // Return the destination rectangles of all sprites in insertion order.
        // Invisible spacers are excluded. The rectangles stay in the same order
        // while the layer scrolls and recycles its sprites.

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

} // namespace SDLGameEngine
