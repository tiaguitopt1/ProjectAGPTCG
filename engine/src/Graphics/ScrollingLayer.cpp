
#include "SDLGameEngine/ScrollingLayer.h"
#include "SDLGameEngine/Texture.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace SDLGameEngine {

    // ------------------------------------------------------------
    // Constructor
    // ------------------------------------------------------------

    ScrollingLayer::ScrollingLayer(
        float viewportHeight,
        float speed,
        float spacing
    )
        : m_viewportHeight(viewportHeight),
        m_speed(speed),
        m_spacing(spacing)
    {
    }


    // ------------------------------------------------------------
    // Add sprite
    // ------------------------------------------------------------

    bool ScrollingLayer::addSprite(
        const Texture& texture,
        const Rectangle& source,
        const Rectangle& destination
    )
    {
        // Make sure the texture has been loaded.

        if (!texture.isValid()) {
            return false;
        }


        // Validate layer parameters.

        if (!std::isfinite(m_viewportHeight) ||
            !std::isfinite(m_speed) ||
            !std::isfinite(m_spacing) ||
            m_viewportHeight <= 0.0f ||
            m_spacing < 0.0f) {

            return false;
        }


        // Validate source rectangle.

        if (!std::isfinite(source.x) ||
            !std::isfinite(source.y) ||
            !std::isfinite(source.width) ||
            !std::isfinite(source.height) ||
            source.x < 0.0f ||
            source.y < 0.0f ||
            source.width <= 0.0f ||
            source.height <= 0.0f ||
            source.x + source.width > texture.getWidth() ||
            source.y + source.height > texture.getHeight()) {

            return false;
        }


        // Validate destination rectangle.

        if (!std::isfinite(destination.x) ||
            !std::isfinite(destination.y) ||
            !std::isfinite(destination.width) ||
            !std::isfinite(destination.height) ||
            destination.width <= 0.0f ||
            destination.height <= 0.0f) {

            return false;
        }


        // Create a new sprite instance.

        Sprite sprite;

        sprite.texture = &texture;
        sprite.source = source;
        sprite.destination = destination;
        sprite.isSpacer = false;


        // Add the sprite to the layer.

        m_sprites.push_back(sprite);

        return true;
    }


    // ------------------------------------------------------------
    // Add invisible spacer
    // ------------------------------------------------------------

    bool ScrollingLayer::addSpacer(
        float y,
        float height
    )
    {
        // Validate parameters.

        if (!std::isfinite(m_viewportHeight) ||
            !std::isfinite(m_speed) ||
            !std::isfinite(m_spacing) ||
            !std::isfinite(y) ||
            !std::isfinite(height) ||
            m_viewportHeight <= 0.0f ||
            m_spacing < 0.0f ||
            height <= 0.0f) {

            return false;
        }


        // Create an invisible element.
        // It has no texture and zero width, but keeps its height.

        Sprite spacer;

        spacer.texture = nullptr;
        spacer.source = { 0.0f, 0.0f, 0.0f, 0.0f };

        spacer.destination = {
            0.0f,
            y,
            0.0f,
            height
        };

        spacer.isSpacer = true;


        // Add the spacer to the scrolling sequence.

        m_sprites.push_back(spacer);

        return true;
    }


    // ------------------------------------------------------------
    // Update scrolling layer
    // ------------------------------------------------------------

    void ScrollingLayer::update(float deltaTime)
    {
        if (!std::isfinite(deltaTime) ||
            deltaTime <= 0.0f ||
            !std::isfinite(m_speed) ||
            m_speed == 0.0f ||
            m_sprites.empty()) {

            return;
        }


        // --------------------------------------------------------
        // 1. Move every element
        // --------------------------------------------------------

        for (Sprite& sprite : m_sprites) {

            sprite.destination.y += m_speed * deltaTime;
        }


        // --------------------------------------------------------
        // 2. Find elements that have completely left the viewport
        // --------------------------------------------------------

        std::vector<std::size_t> recycledIndices;

        std::vector<bool> pendingRecycling(
            m_sprites.size(),
            false
        );


        for (std::size_t i = 0; i < m_sprites.size(); ++i) {

            const Rectangle& destination =
                m_sprites[i].destination;


            bool hasLeftViewport = false;


            // Downward scrolling:
            // The element has completely left through the bottom.

            if (m_speed > 0.0f &&
                destination.y >= m_viewportHeight) {

                hasLeftViewport = true;
            }


            // Upward scrolling:
            // The element has completely left through the top.

            else if (m_speed < 0.0f &&
                destination.y + destination.height <= 0.0f) {

                hasLeftViewport = true;
            }


            if (hasLeftViewport) {

                recycledIndices.push_back(i);

                pendingRecycling[i] = true;
            }
        }


        // Nothing needs to be repositioned.

        if (recycledIndices.empty()) {
            return;
        }


        // --------------------------------------------------------
        // 3. Recycle elements for downward scrolling
        // --------------------------------------------------------

        if (m_speed > 0.0f) {

            // Process the elements that are furthest down first.
            // This preserves the order of the scrolling sequence.

            std::sort(
                recycledIndices.begin(),
                recycledIndices.end(),
                [this](std::size_t left, std::size_t right)
                {
                    return m_sprites[left].destination.y >
                        m_sprites[right].destination.y;
                }
            );


            for (std::size_t index : recycledIndices) {

                Sprite& sprite = m_sprites[index];


                // Find the element currently closest to the top.
                // Already recycled elements are included.

                bool hasAnchor = false;

                float topmostY = 0.0f;


                for (std::size_t i = 0; i < m_sprites.size(); ++i) {

                    if (pendingRecycling[i]) {
                        continue;
                    }

                    const float elementY =
                        m_sprites[i].destination.y;


                    if (!hasAnchor || elementY < topmostY) {

                        topmostY = elementY;

                        hasAnchor = true;
                    }
                }


                // Position this element above the current sequence.

                if (hasAnchor) {

                    sprite.destination.y =
                        topmostY -
                        sprite.destination.height -
                        m_spacing;
                }
                else {

                    // If every element has left the viewport,
                    // restart the sequence above the window.

                    sprite.destination.y =
                        -sprite.destination.height -
                        m_spacing;
                }


                // This element has now been repositioned.

                pendingRecycling[index] = false;
            }
        }


        // --------------------------------------------------------
        // 4. Recycle elements for upward scrolling
        // --------------------------------------------------------

        else if (m_speed < 0.0f) {

            // Process the elements that are furthest up first.

            std::sort(
                recycledIndices.begin(),
                recycledIndices.end(),
                [this](std::size_t left, std::size_t right)
                {
                    return m_sprites[left].destination.y <
                        m_sprites[right].destination.y;
                }
            );


            for (std::size_t index : recycledIndices) {

                Sprite& sprite = m_sprites[index];


                // Find the element currently furthest down.

                bool hasAnchor = false;

                float bottommostY = 0.0f;


                for (std::size_t i = 0; i < m_sprites.size(); ++i) {

                    if (pendingRecycling[i]) {
                        continue;
                    }

                    const Rectangle& destination =
                        m_sprites[i].destination;

                    const float elementBottom =
                        destination.y + destination.height;


                    if (!hasAnchor ||
                        elementBottom > bottommostY) {

                        bottommostY = elementBottom;

                        hasAnchor = true;
                    }
                }


                // Position this element below the current sequence.

                if (hasAnchor) {

                    sprite.destination.y =
                        bottommostY + m_spacing;
                }
                else {

                    sprite.destination.y =
                        m_viewportHeight + m_spacing;
                }


                pendingRecycling[index] = false;
            }
        }
    }


    // ------------------------------------------------------------
    // Render scrolling layer
    // ------------------------------------------------------------

    void ScrollingLayer::render(Renderer& renderer) const
    {
        for (const Sprite& sprite : m_sprites) {

            // Spacers are invisible and have no texture.

            if (sprite.isSpacer ||
                sprite.texture == nullptr ||
                !sprite.texture->isValid()) {

                continue;
            }


            renderer.drawTexture(
                *sprite.texture,
                sprite.source,
                sprite.destination
            );
        }
    }


    // ------------------------------------------------------------
    // Get sprite count
    // ------------------------------------------------------------

    std::size_t ScrollingLayer::getSpriteCount() const noexcept
    {
        std::size_t count = 0;

        for (const Sprite& sprite : m_sprites) {

            if (!sprite.isSpacer) {
                ++count;
            }
        }

        return count;
    }


    // ------------------------------------------------------------
    // Get sprite destination rectangles
    // ------------------------------------------------------------

    std::vector<Rectangle> ScrollingLayer::getSpriteDestinations() const
    {
        std::vector<Rectangle> destinations;
        destinations.reserve(getSpriteCount());

        for (const Sprite& sprite : m_sprites) {

            if (!sprite.isSpacer) {
                destinations.push_back(sprite.destination);
            }
        }

        return destinations;
    }

} // namespace SDLGameEngine
