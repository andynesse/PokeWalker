#include "settings_screen.h"
#include "../ui_controller.h"

void SettingsScreen::render(const GameState& state)
{
    renderer.print("Settings", 0, 0, 2);
    renderer.print("Red: Menu", 0, 24, 1);
}

void SettingsScreen::handle(
    const GameButtonEvent& event,
    const GameState& state,
    UIController& controller
)
{
    switch (event.button) {
        case ButtonColor::RED:
            if (event.pressType == ButtonPressType::BUTTON_SHORT_PRESS) {
                controller.activeScreen = &controller.menuScreen;
            }
            break;
    }
}