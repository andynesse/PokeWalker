#pragma once

#include <stdint.h>
#include "pokemon/pokemon.h"

struct GameState
{
    Pokemon activePokemon;

    uint32_t totalSteps = 0;
    uint32_t stepsToday = 0;

    uint32_t gameTime = 0;
};
