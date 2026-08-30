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

    const unsigned long now = millis();
    bootStartedMs = now;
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
        now - lastSensorUpdateMs >= SENSOR_UPDATE_INTERVAL_MS) {
        lastSensorUpdateMs = now;
        if (sensorUpdate()) {
            stepDetector.update(getSensorData(), now);
        }
    }

    GameEvent event;
    while (eventBus.poll(event)) {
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
        now - bootStartedMs >= BOOT_SCREEN_DURATION_MS) {
        uiController.setHomeScreen();
    }

    if (now - lastDisplayUpdateMs >= DISPLAY_UPDATE_INTERVAL_MS) {
        lastDisplayUpdateMs = now;
        uiController.render(game.getGameState());
    }
}
