#include "stdio.h"
#include "home_screen.h"
#include "../ui_controller.h"

const char* formatLine(const char* prefix, uint32_t number) {
    static char buffer[32];
    snprintf(buffer, sizeof(buffer), "%s%lu", prefix, (unsigned long)number);
    return buffer;
}

void HomeScreen::render(const GameState& state)
{
    renderer.writeLine("Main", 0, 0, 2);
    renderer.writeLine("Black: menu", 0, 24, 1);
    renderer.writeLine(formatLine("Steps: ", state.totalSteps), 0, 36, 1);
}

void HomeScreen::handle(
    const GameButtonEvent& event,
    const GameState& state,
    UIController& controller
)
{
    switch (event.button) {
        case ButtonId::BUTTON_2:
            if (event.pressType == ButtonPressType::BUTTON_SHORT_PRESS) {
                controller.activeScreen = &controller.menuScreen;
            }
            break;
    }
}