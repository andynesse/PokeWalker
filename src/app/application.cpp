#include "esp_timer.h"
#include "esp_log.h"
#include "application.h"

#include "../hardware/buttons.h"
#include "../hardware/sensor.h"

namespace 
{
    const char *TAG = "GAME";
}

Application::Application()
    : stepDetector(eventBus),
      buttonEventAdapter(eventBus)
{
}

void Application::init()
{
    buttonsInit();

    uint64_t now = static_cast<uint64_t>(esp_timer_get_time());
    bootStartedUs = now;
    uiController.init();
    if (!spriteManager.init()) {
        ESP_LOGI(TAG, "LiteFS mount failed!");
    }
    stepDetector.init(now);
    game.init(now);
}

void Application::update(uint64_t now)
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
