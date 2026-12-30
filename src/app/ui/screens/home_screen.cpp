#include "esp_log.h"
#include <stdio.h>
#include "home_screen.h"
#include "../ui_controller.h"

const char* formatLine(const char* prefix, uint32_t number) {
    static char buffer[32];
    snprintf(buffer, sizeof(buffer), "%s%lu", prefix, (unsigned long)number);
    return buffer;
}

void HomeScreen::render(const GameState& state)
{
    if (state.activePokemon.currentExpWalked < state.activePokemon.experienceToLevelUp) {
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%lu / %lu", state.activePokemon.currentExpWalked, state.activePokemon.experienceToLevelUp);
        renderer.writeLine(buffer, 0, 0, 2);
    } else {
        renderer.writeLine("Level Up!", 0, 0, 2);
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%lu / %lu", state.activePokemon.currentExpWalked, state.activePokemon.experienceToLevelUp);
        renderer.writeLine(buffer, 0, 16, 2);
    }
   
    if (spriteManager.loadSlot(
            FileSlot::ACTIVE,
            sprite))
    {
        renderer.drawBitmap(sprite.data, 0, 18, sprite.width, sprite.height);
    } else {
        ESP_LOGI("LOADSLOT", "Failed to load slot");
    }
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
        default: break;
    }
}