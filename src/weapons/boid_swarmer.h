#ifndef BOID_SWARMER_H
#define BOID_SWARMER_H

#include "../boid_sim.h"
#include "../engine.h"
#include <raylib.h>

typedef struct BoidSwarmer {
    BoidSim sim;
    size_t maxBoids;
    int timeSinceLastSpawn;
    int spawnRate;
    int damage;

    float theta;
    float r;

    Vector2 velocity;
} BoidSwarmer;

BoidSwarmer BoidSwarmerInit();
void BoidSwarmerDenit(BoidSwarmer swarmer);

void BoidSwarmerDraw(GameState * state, BoidSwarmer * swarmer);
void BoidSwarmerTick(GameState * state, BoidSwarmer * swarmer);
void BoidSwarmerMove(GameState * state, BoidSwarmer * swarmer, float dt);

#endif
