#include "application.h"

#include "../hardware/buttons.h"
#include "../hardware/sensor.h"

#include <Arduino.h>

Application::Application()
    : stepDetector(eventBus),
      buttonEventAdapter(eventBus)
{
}

void Application::init()
{
    buttonsInit();

    const unsigned long now = micros();
    bootStartedUs = now;
    uiController.init();
    if (!spriteManager.init()) {
        Serial.println("LiteFS mount failed!");
    }
    stepDetector.init(now);
    game.init(now);
}

void Application::update(unsigned long now)
{
    buttonsUpdate(now);
    buttonEventAdapter.update();

    if (sensorIsReady() &&
        now - lastSensorUpdateUs >= SENSOR_UPDATE_INTERVAL_US) {
        lastSensorUpdateUs = now;
        if (sensorUpdate()) {
            stepDetector.update(getSensorData(), now);
        }
    }

    GameEvent event;
    while (eventBus.poll(event)) {
        updateDisplay = true;
        game.handleEvent(event);
        if (std::holds_alternative<GameButtonEvent>(event)) {
            uiController.handleEvent(
                std::get<GameButtonEvent>(event),
                game.getGameState()
            );
        }
    }

    game.update(now);

    if (uiController.isBooting() &&
        now - bootStartedUs >= BOOT_SCREEN_DURATION_US) {
        updateDisplay = true;
        uiController.setHomeScreen();
    }

    if (now - lastDisplayUpdateUs >= DISPLAY_UPDATE_INTERVAL_US && updateDisplay) {
        lastDisplayUpdateUs = now;
        uiController.render(game.getGameState());
        updateDisplay = false;
    }
}
