#pragma once

#include "SDLGameEngine/InputState.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>

namespace SDLGameEngine {

    class InputManager final {
    public:

        InputManager() = default;

        ~InputManager();

        InputManager(const InputManager&) = delete;
        InputManager& operator=(const InputManager&) = delete;

        // Detect and open an already connected gamepad.
        void initialize();

        // Process gamepad connection and disconnection events.
        void processEvent(const SDL_Event& event);

        // Return the current abstract input actions.
        InputState getState() const;

        // Close the active gamepad.
        void shutdown();


    private:

        bool openGamepad(SDL_JoystickID instanceId);

        void openFirstAvailableGamepad();

        void closeGamepad();

        SDL_Gamepad* m_gamepad = nullptr;

        SDL_JoystickID m_gamepadId = 0;
    };

} // namespace SDLGameEngine