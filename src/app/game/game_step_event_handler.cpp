#include "game_step_event_handler.h"

void GameStepEventHandler::handle(
    const GameStepEvent& event,
    GameState& state)
{
    state.totalSteps++;
    state.stepsToday++;
}