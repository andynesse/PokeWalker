#pragma once

#include <stdint.h>
#include "../../game/pokemon/pokemon.h"

struct Sprite
{
    FileSlot slot = FileSlot::NONE;
    const uint8_t* data;
    uint16_t width;
    uint16_t height;
};

struct SpriteCacheEntry
{
    FileSlot slot = FileSlot::NONE;
    uint8_t data[288];
    uint8_t width;
    uint8_t height;
};