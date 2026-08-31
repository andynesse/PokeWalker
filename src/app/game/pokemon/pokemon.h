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
};

enum PokemonSpecies : uint8_t
{
    POKEMON_SPECIES_1 = 0,
    POKEMON_SPECIES_2 = 1,
    POKEMON_SPECIES_3 = 2,
    POKEMON_SPECIES_4 = 3,
    POKEMON_SPECIES_5 = 4,
    POKEMON_SPECIES_6 = 5,
    POKEMON_SPECIES_7 = 6,
    POKEMON_SPECIES_8 = 7,
    POKEMON_SPECIES_9 = 8,
    POKEMON_SPECIES_10 = 9,
    POKEMON_SPECIES_11 = 10,
    POKEMON_SPECIES_12 = 11,
    POKEMON_SPECIES_13 = 12,
    POKEMON_SPECIES_14 = 13,
    POKEMON_SPECIES_15 = 14,
    POKEMON_SPECIES_16 = 15,
};

struct Pokemon
{
    uint16_t id = POKEMON_ID_NONE;
    PokemonSpecies species = POKEMON_SPECIES_1;
};

struct ActivePokemon
{
    Pokemon pokemon;
    uint32_t experienceToLevelUp = 0;
};