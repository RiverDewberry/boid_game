#ifndef BOID_ENTITY_H
#define BOID_ENTITY_H

#include "../engine.h"
#include "../boid_sim.h"

#include <raylib.h>

typedef struct BoidEntityData {
    Rectangle area;
    Hitbox hbox;
    float scaleFactor;

    float health;
    float maxHealth;
    float regen;

    size_t index;
    EntityRef swarm;
} BoidEntityData;

typedef struct BoidEntityInitParams {
    float maxSpeed;
    float maxLinearAcc;
    float maxRadialAcc;
    float health;
    float regen;
    float scaleFactor;
    Vector2 dims;
} BoidEntityInitParams;

Entity BoidEntityInit(
        Team team,
        EntityRef swarm,
        BoidEntityInitParams params,
        Vector2 startingPos
        );

void BoidEntityDeinit(Entity entity);

void BoidEntityDraw(GameState * state, Entity boid);

void BoidEntityTick(GameState * state, Entity * boid);
void BoidEntityMove(GameState * state, Entity * boid, float dt);
void BoidEntityCollide(GameState * state, Entity * boid, Entity * other);
void BoidEntityCheckDeath(GameState * state, Entity * boid);

#endif
