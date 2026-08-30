#include "boot_screen.h"
#include "../ui_controller.h"

void BootScreen::render(const GameState& state)
{
    renderer.writeLine("Booting...", 0, 0, 2);
}

void BootScreen::handle(
    const GameButtonEvent& event,
    const GameState& state,
    UIController& controller
)
{
    return;
}