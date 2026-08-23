#pragma once

#include "I_ui_screen.h"
#include "screens/boot_screen.h"
#include "screens/home_screen.h"
#include "screens/menu_screen.h"
#include "screens/settings_screen.h"

class UIController
{
public:
    void init();
    void handleEvent(
        const GameButtonEvent& event,
        const GameState& state
    );

    void render(const GameState& state);

    void setHomeScreen() { activeScreen = &homeScreen; }

    bool isBooting() const { return activeScreen == &bootScreen; }

    HomeScreen homeScreen;
    MenuScreen menuScreen;
    SettingsScreen settingsScreen;
    BootScreen bootScreen;

    IUIScreen* activeScreen = nullptr;
};