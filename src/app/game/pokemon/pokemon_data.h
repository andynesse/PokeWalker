#pragma once

#include "pokemon.h"
#include "esp_littlefs.h"

bool getPokemonByFileSlot(Pokemon &pokemon, FileSlot slot);

bool getPokemonByDexId(Pokemon &pokemon, uint16_t dex_id);

uint8_t getAllCatchablePokemon(Pokemon *pokemonArray, uint8_t maxSize);