#pragma once

#include "../events/game_events.h"
#include "game_save.h"

#include <cstdint>

class Game
{
public:
    void init(uint64_t now);
    void update(uint64_t now);
    void handleEvent(const GameEvent &event);

    const GameState &getGameState() const; 

    void saveGame();

    void loadGame();

    void restoreGameState(const GameSaveData& data);
    void initializeNewGame();

private:
    GameState gameState;
    GameSave gameSave;
    uint64_t startTime = 0;
};
