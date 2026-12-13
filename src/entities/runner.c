#include "runner.h"

#include <raylib.h>

Entity RunnerInit(void);
void RunnerDeinit(Entity * entity);

void RunnerDraw(GameState * state, Entity runner);

void RunnerMove(GameState * state, Entity * runner, float dt);
void RunnerTick(GameState * state, Entity * runner);
void RunnerCollide(GameState * state, Entity * runner, Entity * other);
void RunnerCheckDeath(GameState * state, Entity * runner);
