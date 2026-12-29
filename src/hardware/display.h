#ifndef DISPLAY_H
#define DISPLAY_H

#include <cstdint>
#include "driver/i2c_master.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

bool displayInit(i2c_master_bus_handle_t bus_handle);

void displayClear();

void displayPrint(const char *text, int x, int y, int size);

void displayBitmap(const uint8_t *bitmap, int x, int y, int width, int height);

void displayShow();

#endif