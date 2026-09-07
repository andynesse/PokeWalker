#pragma once

#include "sprite.h"
#include "../../game/pokemon/pokemon.h"

class SpriteManager
{
public:
    bool init();

    bool loadSlot(
        FileSlot slot,
        Sprite& sprite
    );

private:
    uint8_t spriteBuffer[288]; // 48x48 pixels, 1 bit per pixel, 6 bytes per row, 48 rows
    SpriteCacheEntry spriteCache[6];
    int8_t cacheTail = -1;
};