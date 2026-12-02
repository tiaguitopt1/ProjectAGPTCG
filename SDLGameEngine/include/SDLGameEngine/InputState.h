#pragma once

namespace SDLGameEngine {

    // These actions are independent of the physical input devices.
    struct InputState {
        bool moveLeft = false;
        bool moveRight = false;
        bool moveUp = false;
        bool moveDown = false;
        bool fire = false;
    };

}