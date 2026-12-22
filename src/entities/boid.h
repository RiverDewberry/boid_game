#ifndef BOID_ENTITY_H
#define BOID_ENTITY_H

#include "../engine.h"
#include "../boid_sim.h"

#include <raylib.h>

typedef struct BoidEntityData {
    Rectangle area;
    Hitbox hbox;

    float health;

    size_t index;
    BoidSim * sim;
} BoidEntityData;

typedef struct BoidEntityInitParams {
    float maxSpeed;
    float maxLinearAcc;
    float maxRadialAcc;
    float health;
    Vector2 dims;
} BoidEntityInitParams;

Entity BoidEntityInit(
        Team team,
        BoidSim * sim,
        BoidEntityInitParams params,
        Vector2 startingPos
        );

void BoidEntityDeinit(Entity entity);

void BoidEntityDraw(GameState * state, Entity boid);

void BoidEntityMove(GameState * state, Entity * boid, float dt);
void BoidEntityCollide(GameState * state, Entity * boid, Entity * other);
void BoidEntityCheckDeath(GameState * state, Entity * boid);

#endif
