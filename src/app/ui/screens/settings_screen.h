#pragma once

#include "../I_ui_screen.h"

class SettingsScreen : public IUIScreen
{
public:
    void render(const GameState& state) override;

    void handle(
        const GameButtonEvent& event,
        const GameState& state,
        UIController& controller
    ) override;

private:
    GameRenderer renderer;
};