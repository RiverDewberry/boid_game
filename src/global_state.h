#ifndef GLOBAL_STATE_H
#define GLOBAL_STATE_H

#include "boid_sim.h"

typedef enum GameScreen {
    MAIN_MENU,
    IN_GAME,
    IN_GAME_PAUSED,
} GameScreen;

typedef struct GameState {
    GameScreen screen;
    BoidSim boids;
} GameState;

GameState GameStateInit();
void GameStateDeinit(GameState * gameState);

void TickGameState(GameState * gameState);
void DrawGameState(GameState gameState);

#endif
