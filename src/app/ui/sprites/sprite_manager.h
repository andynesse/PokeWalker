#pragma once

#include "sprite.h"

class SpriteManager
{
public:
    bool init();

    bool loadSlot(
        uint8_t slot,
        Sprite& sprite
    );

private:
    uint8_t spriteBuffer[288]; // 48x48 pixels, 1 bit per pixel, 6 bytes per row, 48 rows
};