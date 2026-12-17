#include "runner.h"
#include "../engine.h"

#include <raylib.h>
#include <stdlib.h>

Entity RunnerInit(void)
{
    return (Entity) {
        .data = NULL,
        .team = ENEMY_TEAM,
        .hitbox = NULL,
        .isDead = 1,
        .type = RUNNER_ENTITY
    };
}
void RunnerDeinit(Entity entity)
{
    return;
}

void RunnerDraw(GameState * state, Entity runner)
{
    return;
}

void RunnerMove(GameState * state, Entity * runner, float dt)
{
    return;
}

void RunnerTick(GameState * state, Entity * runner)
{
    return;
}

void RunnerCollide(GameState * state, Entity * runner, Entity * other)
{
    return;
}

void RunnerCheckDeath(GameState * state, Entity * runner)
{
    return;
}
