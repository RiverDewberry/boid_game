#ifndef PLAYER_ENTITY_H
#define PLAYER_ENTITY_H

#include "../entity.h"

typedef struct RunnerData {
    
} RunnerData;

Entity RunnerInit(void);
void RunnerDeinit(Entity * entity);

void RunnerDraw(GameState * state, Entity runner);

void RunnerMove(GameState * state, Entity * runner, float dt);
void RunnerTick(GameState * state, Entity * runner);
void RunnerCollide(GameState * state, Entity * runner, Entity * other);
void RunnerCheckDeath(GameState * state, Entity * runner);

#endif
