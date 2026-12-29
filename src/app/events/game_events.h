#pragma once

#include <cstdint>
#include <variant>

enum class ButtonPressType : uint8_t
{
    BUTTON_SHORT_PRESS,
    BUTTON_LONG_PRESS,
    BUTTON_RELEASE,
};

enum class ButtonId : uint8_t
{
    BUTTON_1,
    BUTTON_2,
    BUTTON_3,
};

struct GameButtonEvent
{
    ButtonId button;
    ButtonPressType pressType;
};

struct GameStepEvent
{
    uint64_t timestamp;
};

using GameEvent = std::variant<
    GameButtonEvent,
    GameStepEvent
>;
