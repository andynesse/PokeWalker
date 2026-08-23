#include "game_renderer.h"

#include "../../hardware/display.h"

void GameRenderer::print(const char *text, int x, int y, int size)
{
    displayPrint(text, x, y, size);
}