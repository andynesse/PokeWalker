#include "settings_screen.h"
#include "../ui_controller.h"

void SettingsScreen::render(const GameState& state)
{
    renderer.writeLine("Settings", 0, 0, 2);

    //Pokemon pokemon;

    //if (!getPokemonByDexId(pokemon, state.activePokemon.pokemonInstance.dex_id)) {
    //    renderer.writeLine("Error loading Pokemon", 0, 18, 1);
    //    return;
    //}

    if (spriteManager.loadSlot(
            FileSlot::ACTIVE,
            sprite))
    {
        renderer.drawBitmap(sprite.data, 0, 18, sprite.width, sprite.height);
    }
    //renderer.writeLine("Red: Menu", 0, 24, 1);
    //const uint8_t *bitmap1 = staryu_48x48; // Placeholder for future settings options
    //renderer.drawBitmap(bitmap1, 0, 18, 48, 48);
    //const uint8_t *bitmap2 = charmander_2_48x48; // Placeholder for future settings options
    //renderer.drawBitmap(bitmap2, 48, 18, 48, 48); // Placeholder for future settings options
}

void SettingsScreen::handle(
    const GameButtonEvent& event,
    const GameState& state,
    UIController& controller
)
{
    switch (event.button) {
        case ButtonId::BUTTON_1:
            if (event.pressType == ButtonPressType::BUTTON_SHORT_PRESS) {
                controller.activeScreen = &controller.menuScreen;
            }
            break;
        default: break;
    }
}