#pragma once

namespace SDLGameEngine {

    // Abstract input actions available to the game.
    // These values do not depend on physical input devices.
    struct InputState {

        // Movement actions.
        bool moveLeft = false;
        bool moveRight = false;
        bool moveUp = false;
        bool moveDown = false;

        // Fire action.
        bool fire = false;
    };

} // namespace SDLGameEngine