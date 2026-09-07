#include "game_save.h"
#include <LittleFS.h>
#include <stdbool.h>
#include "pokemon/pokemon_data.h"


GameSaveData GameSave::createSaveData(const GameState& state)
{
    GameSaveData data;
    data.activePokemon = state.activePokemon;
    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        data.inventory[i] = state.inventory[i];
    }
    data.totalSteps = state.totalSteps;
    data.gameTime = state.gameTime;
    data.area = state.area;

    return data;
}

bool GameSave::save(GameSaveData& data)
{
    GameSaveFile saveFile;
    saveFile.magic = GAME_SAVE_MAGIC;
    saveFile.version = GAME_SAVE_VERSION;
    saveFile.data = data;
    saveFile.crc = 0;

    char path[32];

    snprintf(path, sizeof(path), "/save/game_save.bin");

    File file = LittleFS.open(path, "w");

    if (!file) {
        return false;
    }

    size_t bytesWritten = file.write((uint8_t*)&saveFile, sizeof(saveFile));
    file.close();

    if (bytesWritten != sizeof(saveFile)) {
        return false;
    }
    return true;
}

bool GameSave::load(GameSaveData& data)
{
    char path[32];

    snprintf(path, sizeof(path), "/save/game_save.bin");

    File file = LittleFS.open(path, "r");

    if (!file) {
        return false;
    }

    GameSaveFile saveFile;
    size_t bytesRead = file.read((uint8_t*)&saveFile, sizeof(saveFile));
    file.close();

    if (bytesRead != sizeof(saveFile)) {
        return false;
    }

    data = saveFile.data;

    return true;
}

bool GameSave::createNewGame(GameSaveData& data)
{
    Pokemon pokemon;
    if (!getPokemonByFileSlot(pokemon, FileSlot::ACTIVE)) {
        pokemon.dex_id = 1;
        //return false;
    }
    data.activePokemon.pokemonInstance.id = 1;
    data.activePokemon.pokemonInstance.dex_id = pokemon.dex_id;
    data.activePokemon.experienceToLevelUp = 1000;
    data.activePokemon.currentExpWalked = 0;

    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        data.inventory[i].id = 0;
        data.inventory[i].dex_id = 0;
    }

    data.totalSteps = 0;
    data.gameTime = 0;
    data.area = 0;

    return save(data);
}