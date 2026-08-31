#include "game.h"
#include "game_step_event_handler.h"

#include <stdexcept>
#include <Arduino.h>
#include <variant>

namespace
{
    static const unsigned long STARTUP_TIME_MS = 1500;
}

void Game::init(unsigned long now)
{
    startTime = now;
    gameState = GameState();
    loadGame();
}

void Game::update(unsigned long now)
{
    gameState.gameTime = now - startTime;
    if (gameState.gameTime < STARTUP_TIME_MS)
    {
        return;
    }
    if (gameState.isDirty && gameState.dirtyStartTime == 0)
    {
        gameState.dirtyStartTime = now;
    }
    if (gameState.isDirty && now - gameState.dirtyStartTime >= 30000) 
    {
        saveGame();
        gameState.isDirty = false;
        gameState.dirtyStartTime = 0;
    }
}

void Game::handleEvent(const GameEvent &event)
{
    if (std::holds_alternative<GameStepEvent>(event))
    {
        const GameStepEvent &stepEvent = std::get<GameStepEvent>(event);
        GameStepEventHandler::handle(stepEvent, gameState);
    }
}

void Game::stepIncrement()
{
    gameState.totalSteps++;
}

const GameState &Game::getGameState() const
{
    return gameState;
}

void Game::loadGame()
{
    GameSaveData data;
    if (!gameSave.load(data)) {
        Serial.println("No save file found, creating new game");
        initializeNewGame();
        return;
    }
    Serial.println("Game loaded successfully");
    restoreGameState(data);
}

void Game::saveGame()
{
    GameSaveData data = gameSave.createSaveData(gameState);
    if (!gameSave.save(data)) {
        throw std::runtime_error("Failed to save game");
    }
    Serial.println("Game saved successfully");
}

void Game::restoreGameState(const GameSaveData& data)
{
    gameState.activePokemon = data.activePokemon;
    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        gameState.inventory[i] = data.inventory[i];
    }
    gameState.totalSteps = data.totalSteps;
    gameState.gameTime = data.gameTime;
    gameState.area = data.area;
}


void Game::initializeNewGame()
{
    GameSaveData data;
    if (!gameSave.createNewGame(data)) {
        throw std::runtime_error("Failed to create new game");
    }
    restoreGameState(data);
}