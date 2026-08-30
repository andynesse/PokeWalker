#pragma once

#include "../game/game_state.h"
#include "../../hardware/display.h"

class GameRenderer
{
public:
    void writeLine(const char *text, int x, int y, int size)
    {
        displayPrint(text, x, y, size);
    }

    void drawBitmap(const uint8_t *bitmap, int x, int y, int width, int height)
    {
        displayBitmap(bitmap, x, y, width, height);
    }
};
