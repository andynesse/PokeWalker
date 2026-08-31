#pragma once

#include "../events/game_events.h"
#include "game_save.h"

class Game
{
public:
    void init(unsigned long now);
    void update(unsigned long now);
    void handleEvent(const GameEvent &event);

    void stepIncrement();

    const GameState &getGameState() const; 

    void saveGame();

    void loadGame();

    void restoreGameState(const GameSaveData& data);
    void initializeNewGame();

private:
    GameState gameState;
    GameSave gameSave;
    unsigned long startTime = 0;
};
