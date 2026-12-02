#include "SDLGameEngine/ScrollingLayer.h"
#include "SDLGameEngine/Texture.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace SDLGameEngine {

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


    bool ScrollingLayer::addSprite(
        const Texture& texture,
        const Rectangle& source,
        const Rectangle& destination
    )
    {
        if (!texture.isValid()) {
            return false;
        }

        if (!std::isfinite(m_viewportHeight) ||
            !std::isfinite(m_speed) ||
            !std::isfinite(m_spacing) ||
            m_viewportHeight <= 0.0f ||
            m_spacing < 0.0f) {

            return false;
        }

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

        if (!std::isfinite(destination.x) ||
            !std::isfinite(destination.y) ||
            !std::isfinite(destination.width) ||
            !std::isfinite(destination.height) ||
            destination.width <= 0.0f ||
            destination.height <= 0.0f) {

            return false;
        }

        Sprite sprite;

        sprite.texture = &texture;
        sprite.source = source;
        sprite.destination = destination;
        sprite.isSpacer = false;

        m_sprites.push_back(sprite);

        return true;
    }


    bool ScrollingLayer::addSpacer(
        float y,
        float height
    )
    {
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

        // Spacers keep gaps in the scrolling sequence without being rendered.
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

        m_sprites.push_back(spacer);

        return true;
    }


    void ScrollingLayer::update(float deltaTime)
    {
        if (!std::isfinite(deltaTime) ||
            deltaTime <= 0.0f ||
            !std::isfinite(m_speed) ||
            m_speed == 0.0f ||
            m_sprites.empty()) {

            return;
        }

        for (Sprite& sprite : m_sprites) {
            sprite.destination.y += m_speed * deltaTime;
        }

        std::vector<std::size_t> recycledIndices;

        // Elements waiting to be recycled cannot be used as anchors.
        std::vector<bool> pendingRecycling(
            m_sprites.size(),
            false
        );

        for (std::size_t i = 0; i < m_sprites.size(); ++i) {

            const Rectangle& destination =
                m_sprites[i].destination;

            bool hasLeftViewport = false;

            if (m_speed > 0.0f &&
                destination.y >= m_viewportHeight) {

                hasLeftViewport = true;
            }
            else if (m_speed < 0.0f &&
                destination.y + destination.height <= 0.0f) {

                hasLeftViewport = true;
            }

            if (hasLeftViewport) {
                recycledIndices.push_back(i);
                pendingRecycling[i] = true;
            }
        }

        if (recycledIndices.empty()) {
            return;
        }

        if (m_speed > 0.0f) {

            // Recycle the lowest elements first to preserve their order.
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

                // Find the current topmost element, ignoring pending elements.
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

                if (hasAnchor) {

                    sprite.destination.y =
                        topmostY -
                        sprite.destination.height -
                        m_spacing;
                }
                else {

                    // All elements have left, so restart the sequence above the window.
                    sprite.destination.y =
                        -sprite.destination.height -
                        m_spacing;
                }

                pendingRecycling[index] = false;
            }
        }
        else if (m_speed < 0.0f) {

            // Recycle the highest elements first to preserve their order.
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

                // Find the current bottommost element, ignoring pending elements.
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


    void ScrollingLayer::render(Renderer& renderer) const
    {
        for (const Sprite& sprite : m_sprites) {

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

}