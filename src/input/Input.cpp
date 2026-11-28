#include "LuminaEngine/input/Input.h"
#include <cstring>

namespace Lumina {

const bool* Input::s_keyboardState = nullptr;
std::array<bool, SDL_SCANCODE_COUNT> Input::s_prevKeyboardState{};
Uint32 Input::s_mouseState = 0;
Uint32 Input::s_prevMouseState = 0;
float Input::s_mouseX = 0.0f;
float Input::s_mouseY = 0.0f;

namespace {
bool IsValidMouseButton(Uint8 button) noexcept {
    return button >= 1 && button <= 32;
}

Uint32 MouseButtonMask(Uint8 button) noexcept {
    return IsValidMouseButton(button) ? SDL_BUTTON_MASK(button) : 0;
}

bool IsValidScancode(SDL_Scancode key) noexcept {
    return key >= SDL_SCANCODE_UNKNOWN && key < SDL_SCANCODE_COUNT;
}
}

void Input::Init() {
    int numKeys = 0;
    s_keyboardState = SDL_GetKeyboardState(&numKeys);
    s_prevKeyboardState.fill(false);
    s_mouseState = SDL_GetMouseState(&s_mouseX, &s_mouseY);
    s_prevMouseState = s_mouseState;
}

void Input::Update() {
    if (s_keyboardState) {
        std::memcpy(s_prevKeyboardState.data(), s_keyboardState,
                    SDL_SCANCODE_COUNT * sizeof(bool));
    }
    s_prevMouseState = s_mouseState;
    SDL_GetMouseState(&s_mouseX, &s_mouseY);
}

void Input::ProcessEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            const Uint32 mask = MouseButtonMask(event.button.button);
            s_mouseState |= mask;
            s_mouseX = event.button.x;
            s_mouseY = event.button.y;
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            const Uint32 mask = MouseButtonMask(event.button.button);
            s_mouseState &= ~mask;
            s_mouseX = event.button.x;
            s_mouseY = event.button.y;
            break;
        }
        case SDL_EVENT_MOUSE_MOTION:
            s_mouseX = event.motion.x;
            s_mouseY = event.motion.y;
            break;
        default:
            break;
    }
}

bool Input::GetKey(SDL_Scancode key) noexcept {
    return s_keyboardState && IsValidScancode(key) && s_keyboardState[key];
}

bool Input::GetKeyDown(SDL_Scancode key) noexcept {
    return s_keyboardState && IsValidScancode(key) &&
           s_keyboardState[key] && !s_prevKeyboardState[key];
}

bool Input::GetKeyUp(SDL_Scancode key) noexcept {
    return s_keyboardState && IsValidScancode(key) &&
           !s_keyboardState[key] && s_prevKeyboardState[key];
}

bool Input::GetMouseButton(Uint8 button) noexcept {
    const Uint32 mask = MouseButtonMask(button);
    return mask != 0 && (s_mouseState & mask) != 0;
}

bool Input::GetMouseButtonDown(Uint8 button) noexcept {
    const Uint32 mask = MouseButtonMask(button);
    return mask != 0 && (s_mouseState & mask) != 0 &&
           (s_prevMouseState & mask) == 0;
}

bool Input::GetMouseButtonUp(Uint8 button) noexcept {
    const Uint32 mask = MouseButtonMask(button);
    return mask != 0 && (s_mouseState & mask) == 0 &&
           (s_prevMouseState & mask) != 0;
}

void Input::GetMousePosition(float* x, float* y) noexcept {
    if (x) *x = s_mouseX;
    if (y) *y = s_mouseY;
}

} // namespace Lumina
