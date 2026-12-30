#pragma once

#include "events/event_bus.h"
#include "game/game.h"
#include "ui/ui_controller.h"
#include "ui/sprites/sprite_manager.h"
#include "input/button_event_adapter.h"
#include "steps/step_detector.h"

#include <cstdint>

class Application
{
public:
    Application();

    void init();
    void update(uint64_t now);

private:
    static constexpr uint64_t SENSOR_UPDATE_INTERVAL_US = 12500;
    static constexpr uint64_t DISPLAY_UPDATE_INTERVAL_US = 100000;
    static constexpr uint64_t BOOT_SCREEN_DURATION_US = 100000;

    EventBus eventBus;
    Game game;
    StepDetector stepDetector;
    ButtonEventAdapter buttonEventAdapter;
    SpriteManager spriteManager;
    UIController uiController;
    uint64_t bootStartedUs = 0;
    uint64_t lastSensorUpdateUs = 0;
    uint64_t lastDisplayUpdateUs = 0;
    bool updateDisplay = true;
};
