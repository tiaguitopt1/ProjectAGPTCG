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

        void initialize();

        void processEvent(const SDL_Event& event);

        InputState getState() const;

        void shutdown();


    private:

        bool openGamepad(SDL_JoystickID instanceId);

        void openFirstAvailableGamepad();

        void closeGamepad();

        SDL_Gamepad* m_gamepad = nullptr;

        SDL_JoystickID m_gamepadId = 0;
    };

}