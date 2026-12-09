#include "global_state.h"
#include "boid_sim.h"

GameState GameStateInit()
{
    GameState retval;
    retval.boids = BoidSimInit(64, 32);
    return retval;
}

void GameStateDeinit(GameState *gameState)
{
    BoidSimDeinit(gameState->boids);
}
