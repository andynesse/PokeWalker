#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

bool displayInit();

void displayClear();

void displayPrint(const char *text, int x, int y, int size);

void displayBitmap(const uint8_t *bitmap, int x, int y, int width, int height);

void displayShow();

#endif