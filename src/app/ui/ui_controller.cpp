#include "ui_controller.h"

#include "../../hardware/display.h"

void UIController::init()
{
    activeScreen = &bootScreen;
}

void UIController::handleEvent(
    const GameButtonEvent& event,
    const GameState& state
)
{
    if (activeScreen != nullptr) {
        activeScreen->handle(event, state, *this);
    }
}

void UIController::render(const GameState& state)
{
    displayClear();

    if (activeScreen != nullptr) {
        activeScreen->render(state);
    }

    displayShow();
}
