#pragma once

#include "../game/game_state.h"
#include "../events/game_events.h"
#include "game_renderer.h"

class UIController;

class IUIScreen
{
public:
    virtual ~IUIScreen() = default;

    virtual void render(const GameState& state) = 0;

    virtual void handle(
        const GameButtonEvent& event,
        const GameState& state,
        UIController& controller
    ) = 0;

protected:
    GameRenderer renderer;
};