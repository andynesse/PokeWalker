#pragma once

#ifndef BUTTONS_H
#define BUTTONS_H
#include <Arduino.h>

enum HButtonId {
    BUTTON_1 = 0,
    BUTTON_2 = 1,
    BUTTON_3 = 2
};

enum ButtonEventType {
    BUTTON_EVENT_NONE,
    BUTTON_EVENT_SHORT_PRESS,
    BUTTON_EVENT_LONG_PRESS,
    BUTTON_EVENT_HELD,
    BUTTON_EVENT_RELEASE
};

struct ButtonEvent {
    ButtonEventType type;
    HButtonId button;
};


void buttonsInit();
void buttonsUpdate(unsigned long now);
bool buttonsGetEvent(ButtonEvent &event);
#endif // BUTTONS_H