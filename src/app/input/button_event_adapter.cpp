#include "button_event_adapter.h"

#include "../../hardware/buttons.h"

namespace
{
    ButtonId toGameButton(HButtonId button)
    {
        switch (button) {
        case BUTTON_1:
            return ButtonId::BUTTON_1;
        case BUTTON_2:
            return ButtonId::BUTTON_2;
        case BUTTON_3:
            return ButtonId::BUTTON_3;
        default:
            return ButtonId::BUTTON_1;
        }
    }

    bool toButtonPressType(
        ButtonEventType buttonType,
        ButtonPressType &pressType
    )
    {
        switch (buttonType) {
        case BUTTON_EVENT_SHORT_PRESS:
            pressType = ButtonPressType::BUTTON_SHORT_PRESS;
            return true;
        case BUTTON_EVENT_LONG_PRESS:
            pressType = ButtonPressType::BUTTON_LONG_PRESS;
            return true;
        case BUTTON_EVENT_RELEASE:
            pressType = ButtonPressType::BUTTON_RELEASE;
            return true;
        case BUTTON_EVENT_NONE:
        case BUTTON_EVENT_HELD:
        default:
            return false;
        }
    }
}

ButtonEventAdapter::ButtonEventAdapter(EventBus &eventBus)
    : eventBus(eventBus)
{
}

void ButtonEventAdapter::update()
{
    ButtonEvent buttonEvent;
    while (buttonsGetEvent(buttonEvent)) {
        ButtonPressType pressType;
        if (toButtonPressType(buttonEvent.type, pressType)) {
            eventBus.publish(GameButtonEvent{
                toGameButton(buttonEvent.button),
                pressType
            });
        }
    }
}
