#pragma once

#include <stdint.h>
#include <stddef.h>
#include "pokemon/pokemon.h"

static constexpr uint32_t GAME_SAVE_MAGIC = 0x504B5752;
static constexpr uint16_t GAME_SAVE_VERSION = 1;

static constexpr size_t INVENTORY_SIZE = 5;

struct GameState
{
    ActivePokemon activePokemon;
    PokemonInstance inventory[INVENTORY_SIZE];

    uint32_t totalSteps = 0;
    uint32_t gameTime = 0;

    uint8_t area = 0;

    // Voletile data
    uint32_t lastStepTime;
    bool isDirty = false;
    uint32_t dirtyStartTime = 0;
};

struct GameSaveData{
    ActivePokemon activePokemon;
    PokemonInstance inventory[INVENTORY_SIZE];

    uint32_t totalSteps = 0;
    uint32_t gameTime = 0;

    uint8_t area = 0;
};

struct GameSaveFile
{
    uint32_t magic = GAME_SAVE_MAGIC;
    uint16_t version = GAME_SAVE_VERSION;

    GameSaveData data;
    
    uint32_t crc = 0;
};

class GameSave
{
public:
    bool createNewGame(GameSaveData& data);
    bool save(GameSaveData& data);
    bool load(GameSaveData& data);

    GameSaveData createSaveData(const GameState& state);
};