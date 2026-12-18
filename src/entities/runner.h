#ifndef RUNNER_ENTITY_H
#define RUNNER_ENTITY_H

#include "../engine.h"

#include <raylib.h>

typedef struct RunnerData {
    Rectangle area;
    Hitbox hbox;

    float theta;
    float speed;

    float maxSpeed;
    float maxLinearAcc;
    float maxRadialAcc;
    float health;
    float scaleFactor;

    EntityRef target;

} RunnerData;

typedef struct RunnerInitParams {
    float maxSpeed;
    float maxLinearAcc;
    float maxRadialAcc;
    float health;
    float scaleFactor;
    Vector2 dims;
} RunnerInitParams;

Entity RunnerInit(
        EntityRef target,
        RunnerInitParams params,
        Vector2 startingPos
        );

void RunnerDeinit(Entity entity);

void RunnerDraw(GameState * state, Entity runner);

void RunnerMove(GameState * state, Entity * runner, float dt);
void RunnerTick(GameState * state, Entity * runner);
void RunnerCollide(GameState * state, Entity * runner, Entity * other);
void RunnerCheckDeath(GameState * state, Entity * runner);

#endif
