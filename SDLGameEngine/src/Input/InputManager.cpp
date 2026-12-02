#include "InputManager.h"

#include <SDL3/SDL.h>

namespace SDLGameEngine {

    namespace {

        // Analog stick deadzone.
        // Small values around zero are ignored.
        constexpr Sint16 gamepadDeadzone = 8000;

    }


    // ============================================================
    // DESTRUCTOR
    // ============================================================

    InputManager::~InputManager() {
        shutdown();
    }


    // ============================================================
    // INITIALIZE
    // ============================================================

    void InputManager::initialize() {

        // Try to find a controller already connected.
        // Keyboard input remains available even without a gamepad.

        openFirstAvailableGamepad();
    }


    // ============================================================
    // OPEN GAMEPAD
    // ============================================================

    bool InputManager::openGamepad(SDL_JoystickID instanceId) {

        if (m_gamepad != nullptr) {
            return true;
        }

        if (!SDL_IsGamepad(instanceId)) {
            return false;
        }

        m_gamepad = SDL_OpenGamepad(instanceId);

        if (m_gamepad == nullptr) {

            SDL_Log(
                "InputManager: failed to open gamepad: %s",
                SDL_GetError()
            );

            return false;
        }

        m_gamepadId = instanceId;

        SDL_Log("InputManager: gamepad connected.");

        return true;
    }


    // ============================================================
    // OPEN FIRST AVAILABLE GAMEPAD
    // ============================================================

    void InputManager::openFirstAvailableGamepad() {

        if (m_gamepad != nullptr) {
            return;
        }

        int gamepadCount = 0;

        SDL_JoystickID* gamepadIDs =
            SDL_GetGamepads(&gamepadCount);

        if (gamepadIDs == nullptr) {
            return;
        }

        for (int i = 0; i < gamepadCount; ++i) {

            if (openGamepad(gamepadIDs[i])) {
                break;
            }
        }

        // SDL_GetGamepads returns memory owned by SDL.
        SDL_free(gamepadIDs);
    }


    // ============================================================
    // CLOSE GAMEPAD
    // ============================================================

    void InputManager::closeGamepad() {

        if (m_gamepad == nullptr) {
            return;
        }

        SDL_CloseGamepad(m_gamepad);

        m_gamepad = nullptr;
        m_gamepadId = 0;

        SDL_Log("InputManager: gamepad disconnected.");
    }


    // ============================================================
    // PROCESS EVENTS
    // ============================================================

    void InputManager::processEvent(const SDL_Event& event) {

        switch (event.type) {

        case SDL_EVENT_GAMEPAD_ADDED:

            // Open a newly connected gamepad if none is active.
            if (m_gamepad == nullptr) {
                openGamepad(event.gdevice.which);
            }

            break;


        case SDL_EVENT_GAMEPAD_REMOVED:

            // Check whether the disconnected device is the one
            // currently being used.
            if (m_gamepad != nullptr &&
                m_gamepadId == event.gdevice.which) {

                closeGamepad();

                // Try another controller if one is still connected.
                openFirstAvailableGamepad();
            }

            break;


        default:
            break;
        }
    }


    // ============================================================
    // GET INPUT STATE
    // ============================================================

    InputState InputManager::getState() const {

        InputState input;

        // --------------------------------------------------------
        // 1. Keyboard input
        // --------------------------------------------------------

        const bool* keyboardState =
            SDL_GetKeyboardState(nullptr);

        if (keyboardState != nullptr) {

            input.moveLeft =
                keyboardState[SDL_SCANCODE_LEFT] ||
                keyboardState[SDL_SCANCODE_A];

            input.moveRight =
                keyboardState[SDL_SCANCODE_RIGHT] ||
                keyboardState[SDL_SCANCODE_D];

            input.moveUp =
                keyboardState[SDL_SCANCODE_UP] ||
                keyboardState[SDL_SCANCODE_W];

            input.moveDown =
                keyboardState[SDL_SCANCODE_DOWN] ||
                keyboardState[SDL_SCANCODE_S];

            input.fire =
                keyboardState[SDL_SCANCODE_SPACE];
        }

        // --------------------------------------------------------
        // 2. Gamepad input
        // --------------------------------------------------------

        if (m_gamepad == nullptr ||
            !SDL_GamepadConnected(m_gamepad)) {

            return input;
        }

        // --------------------------------------------------------
        // Left analog stick
        // --------------------------------------------------------

        const Sint16 leftX =
            SDL_GetGamepadAxis(
                m_gamepad,
                SDL_GAMEPAD_AXIS_LEFTX
            );

        const Sint16 leftY =
            SDL_GetGamepadAxis(
                m_gamepad,
                SDL_GAMEPAD_AXIS_LEFTY
            );

        input.moveLeft =
            input.moveLeft || leftX < -gamepadDeadzone;

        input.moveRight =
            input.moveRight || leftX > gamepadDeadzone;

        input.moveUp =
            input.moveUp || leftY < -gamepadDeadzone;

        input.moveDown =
            input.moveDown || leftY > gamepadDeadzone;


        // --------------------------------------------------------
        // D-pad
        // --------------------------------------------------------

        input.moveLeft =
            input.moveLeft ||
            SDL_GetGamepadButton(
                m_gamepad,
                SDL_GAMEPAD_BUTTON_DPAD_LEFT
            );

        input.moveRight =
            input.moveRight ||
            SDL_GetGamepadButton(
                m_gamepad,
                SDL_GAMEPAD_BUTTON_DPAD_RIGHT
            );

        input.moveUp =
            input.moveUp ||
            SDL_GetGamepadButton(
                m_gamepad,
                SDL_GAMEPAD_BUTTON_DPAD_UP
            );

        input.moveDown =
            input.moveDown ||
            SDL_GetGamepadButton(
                m_gamepad,
                SDL_GAMEPAD_BUTTON_DPAD_DOWN
            );


        // --------------------------------------------------------
        // Fire button
        // --------------------------------------------------------

        // Bottom face button:
        // Xbox A / PlayStation Cross.
        input.fire =
            input.fire ||
            SDL_GetGamepadButton(
                m_gamepad,
                SDL_GAMEPAD_BUTTON_SOUTH
            );

        return input;
    }


    // ============================================================
    // SHUTDOWN
    // ============================================================

    void InputManager::shutdown() {

        closeGamepad();
    }

} // namespace SDLGameEngine