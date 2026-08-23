#include "game.h"
#include "game_step_event_handler.h"

#include <variant>

namespace
{
    static const unsigned long STARTUP_TIME_MS = 1500;
}

void Game::init(unsigned long now)
{
    startTime = now;
    gameState = GameState();
}

void Game::update(unsigned long now)
{
    gameState.gameTime = now - startTime;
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