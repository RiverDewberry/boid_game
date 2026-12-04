#ifndef GLOBAL_STATE_H
#define GLOBAL_STATE_H

#include "boid_sim.h"

typedef enum GameScreen {
    IN_GAME
} GameScreen;

typedef struct GameState {
    BoidSim boids;
} GameState;

GameState GameStateInit();
void GameStateDeinit(GameState * gameState);

#endif
