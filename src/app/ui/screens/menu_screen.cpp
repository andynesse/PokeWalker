#include "menu_screen.h"
#include "../ui_controller.h"

void MenuScreen::render(const GameState& state)
{
    renderer.writeLine("Menu", 0, 0, 2);
    renderer.writeLine("Black: settings", 0, 24, 1);
    renderer.writeLine("Red: Home", 0, 36, 1);
}

void MenuScreen::handle(
    const GameButtonEvent& event,
    const GameState& state,
    UIController& controller
)
{
    switch (event.button) {
        case ButtonId::BUTTON_2:
            if (event.pressType == ButtonPressType::BUTTON_SHORT_PRESS) {
                controller.activeScreen = &controller.settingsScreen;
            }
            break;
        case ButtonId::BUTTON_1:
            if (event.pressType == ButtonPressType::BUTTON_SHORT_PRESS) {
                controller.activeScreen = &controller.homeScreen;
            }
            break;
        default: break;
    }
}