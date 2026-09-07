#pragma once

#include "events/event_bus.h"
#include "game/game.h"
#include "ui/ui_controller.h"
#include "ui/sprites/sprite_manager.h"
#include "input/button_event_adapter.h"
#include "steps/step_detector.h"

class Application
{
public:
    Application();

    void init();
    void update(unsigned long now);

private:
    static const unsigned long SENSOR_UPDATE_INTERVAL_MS = 20;
    static const unsigned long DISPLAY_UPDATE_INTERVAL_MS = 100;
    static const unsigned long BOOT_SCREEN_DURATION_MS = 1000;

    EventBus eventBus;
    Game game;
    StepDetector stepDetector;
    ButtonEventAdapter buttonEventAdapter;
    SpriteManager spriteManager;
    UIController uiController;
    unsigned long bootStartedMs = 0;
    unsigned long lastSensorUpdateMs = 0;
    unsigned long lastDisplayUpdateMs = 0;
    bool updateDisplay = true;
};
