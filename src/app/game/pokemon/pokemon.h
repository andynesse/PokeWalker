#pragma once

#include <stdint.h>

enum PokemonID : uint8_t
{
    POKEMON_ID_NONE = 0,
    POKEMON_ID_ACTIVE = 1,
    POKEMON_ID_SLOT_1 = 2,
    POKEMON_ID_SLOT_2 = 3,
    POKEMON_ID_SLOT_3 = 4,
    POKEMON_ID_SLOT_4 = 5,
    POKEMON_ID_SLOT_5 = 6,
    POKEMON_ID_SLOT_6 = 7,
};


struct Pokemon
{
    uint16_t id = POKEMON_ID_NONE;
    uint16_t level = 1;
};

struct ActivePokemon
{
    Pokemon pokemon;
    uint32_t experience = 0;
};