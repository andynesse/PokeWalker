#pragma once

#include <stdint.h>

enum FileSlot : int8_t
{
    NONE = -1,
    ACTIVE = 0,
    SLOT1 = 1,
    SLOT2 = 2,
    SLOT3 = 3,
    SLOT4 = 4,
    SLOT5 = 5,
    SLOT6 = 6,
    SLOT7 = 7,
    SLOT8 = 8,
    SLOT9 = 9,
    SLOT10 = 10,
    SLOT11 = 11,
    SLOT12 = 12,
    SLOT13 = 13,
    SLOT14 = 14,
    SLOT15 = 15,
};

struct Pokemon
{
    uint16_t dex_id = 0;
    FileSlot file = NONE;
    uint8_t rarity = 0;
    char name[16] = {0};
};

struct PokemonInstance
{
    uint32_t id = 0;
    uint16_t dex_id = 0;
};

struct ActivePokemon
{
    PokemonInstance pokemonInstance;
    uint32_t experienceToLevelUp = 0;
    uint32_t currentExpWalked = 0;
    char nickname[16] = {0};
};