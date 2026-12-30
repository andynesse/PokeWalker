#include "buttons.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_err.h"

namespace
{
    constexpr int NUM_BUTTONS = 3;
    constexpr gpio_num_t buttonPins[NUM_BUTTONS] = {
        GPIO_NUM_38,
        GPIO_NUM_39,
        GPIO_NUM_40
    };

    // Button timing

    constexpr uint64_t DEBOUNCE_DELAY_US = 30000;
    constexpr uint64_t LONG_PRESS_US = 600000;
    constexpr uint64_t HELD_INTERVAL_US = 100000;

    // Button state

    struct ButtonState {
        bool rawState;
        bool stableState;

        uint64_t lastRawChangeTime;
        uint64_t pressStartTime;
        uint64_t lastHeldTime;

        bool longPressSent;
    };

    ButtonState buttonStates[NUM_BUTTONS];

    // Event queue

    constexpr int EVENT_QUEUE_SIZE = 8;

    ButtonEvent eventQueue[EVENT_QUEUE_SIZE];
    int eventHead = 0;
    int eventTail = 0;

    // Add event to queue

    void pushEvent(HButtonId button, ButtonEventType type) {
        int nextHead = (eventHead + 1) % EVENT_QUEUE_SIZE;

        if (nextHead == eventTail) {
            return;
        }

        eventQueue[eventHead].button = button;
        eventQueue[eventHead].type = type;
        eventHead = nextHead;
    }
}


// Initialize

void buttonsInit() {
        // Configure GPIO 38, 39, 40 as inputs with internal pull-ups (replaces pinMode INPUT_PULLUP)
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pin_bit_mask = (1ULL << buttonPins[0]) | (1ULL << buttonPins[1]) | (1ULL << buttonPins[2]);
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_ENABLE;

    ESP_ERROR_CHECK(gpio_config(&io_conf));

    uint64_t now = static_cast<uint64_t>(esp_timer_get_time());

    for (int i = 0; i < NUM_BUTTONS; i++) {
        bool state = (gpio_get_level(buttonPins[i]) == 0);
        buttonStates[i].rawState = state;
        buttonStates[i].stableState = state;

        buttonStates[i].lastRawChangeTime = now;
        buttonStates[i].pressStartTime = 0;
        buttonStates[i].lastHeldTime = 0;
        buttonStates[i].longPressSent = false;
    }
}

// Update buttons

void buttonsUpdate(uint64_t now) {
    for (int i = 0; i < NUM_BUTTONS; i++) {

        ButtonState &button = buttonStates[i];
        
        bool rawState = (gpio_get_level(buttonPins[i]) == 0);

        // Raw state changed, reset debounce timer

        if (rawState != button.rawState) {
            button.rawState = rawState;
            button.lastRawChangeTime = now;
        }

        // Wait for debounce

        if (now - button.lastRawChangeTime < DEBOUNCE_DELAY_US) {
            continue;
        }

        // Stable state changed

        if (button.stableState != button.rawState) {

            button.stableState = button.rawState;

            

            if (button.stableState) {

                // PRESS
                button.pressStartTime = now;
                button.lastHeldTime = now;
                button.longPressSent = false;

                
            }
            else {

                // RELEASE
                uint64_t pressDuration = 0;

                if (button.pressStartTime != 0) {
                    pressDuration = now - button.pressStartTime;
                }

                

                if (!button.longPressSent &&
                    button.pressStartTime != 0 &&
                    pressDuration < LONG_PRESS_US) {

                    

                    pushEvent(
                        static_cast<HButtonId>(i),
                        BUTTON_EVENT_SHORT_PRESS
                    );
                }

                pushEvent(
                    static_cast<HButtonId>(i),
                    BUTTON_EVENT_RELEASE
                );

                button.pressStartTime = 0;
                button.lastHeldTime = 0;
                button.longPressSent = false;
            }
        }

        // Button held

        if (button.stableState) {
            uint64_t heldDuration = now - button.pressStartTime;

            // Long press

            if (!button.longPressSent && heldDuration > LONG_PRESS_US) {
                pushEvent(
                    static_cast<HButtonId>(i),
                    BUTTON_EVENT_LONG_PRESS
                );
                button.longPressSent = true;
                button.lastHeldTime = now;
            }

            // Repeat held events

            if (button.longPressSent && 
                now - button.lastHeldTime >= HELD_INTERVAL_US) {
                pushEvent(
                    static_cast<HButtonId>(i),
                    BUTTON_EVENT_HELD
                );

                button.lastHeldTime = now;
            }
        }
    }
}

// Get next event

bool buttonsGetEvent(ButtonEvent &event) {
    if (eventHead == eventTail) {
        return false;
    }

    event = eventQueue[eventTail];

    eventTail = (eventTail + 1) % EVENT_QUEUE_SIZE;

    return true;
}
