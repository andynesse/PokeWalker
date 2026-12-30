#include "game.h"
#include "game_step_event_handler.h"

#include "esp_log.h"
#include <stdexcept>
#include <variant>

namespace
{
    const char *TAG = "GAME";
    static const uint64_t STARTUP_TIME_US = 1500000;
}

void Game::init(uint64_t now)
{
    startTime = now;
    loadGame();
}

void Game::update(uint64_t now)
{
    gameState.gameTime = now - startTime;
    if (gameState.gameTime < STARTUP_TIME_US)
    {
        return;
    }
    if (gameState.isDirty && gameState.dirtyStartTime == 0)
    {
        gameState.dirtyStartTime = now;
    }
    if (gameState.isDirty && now - gameState.dirtyStartTime >= 30000000) 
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

const GameState &Game::getGameState() const
{
    return gameState;
}

void Game::loadGame()
{
    GameSaveData data;
    if (!gameSave.load(data)) {
        ESP_LOGI(TAG, "No save file found, creating new game");
        initializeNewGame();
        return;
    }
    ESP_LOGI(TAG, "Game loaded successfully");
    restoreGameState(data);
}

void Game::saveGame()
{
    GameSaveData data = gameSave.createSaveData(gameState);
    if (!gameSave.save(data)) {
        ESP_LOGE(TAG, "Failed to save game");
        return;
    }
    ESP_LOGI(TAG, "Game saved successfully");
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
        ESP_LOGE(TAG, "Failed to create new game");
        return;
    }
    restoreGameState(data);
}