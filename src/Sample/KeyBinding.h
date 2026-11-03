#pragma once

#include <utility>
#include <variant>
#include <vector>

#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_mouse.h>

namespace ee::input
{
    enum class TriggerState
    {
        Down,
        Held,
        Released,
    };

    enum class MouseButton : int
    {
        Left = SDL_BUTTON_LEFT,
        Middle = SDL_BUTTON_MIDDLE,
        Right = SDL_BUTTON_RIGHT,
        X1 = SDL_BUTTON_X1,
        X2 = SDL_BUTTON_X2,
    };

    using Input = std::variant<SDL_Keycode, MouseButton>;

    struct KeyBinding
    {
        std::vector<std::pair<Input, TriggerState>> inputs;
    };
}
