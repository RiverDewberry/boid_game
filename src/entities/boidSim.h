#ifndef BOID_SIM_ENTITY_H
#define BOID_SIM_ENTITY_H

#include "../engine.h"
#include "../boid_sim.h"

typedef struct BoidSwarmEntityData {
    BoidSim sim;
    char autoTick;
    char autoDie;
} BoidSwarmEntityData;

Entity BoidSwarmEntityInit(BoidSim sim, Team team, char autoTick, char autoDie);
void BoidSwarmEntityDeinit(Entity boidSwarm);

void BoidSwarmEntityTick(GameState * state, Entity * swarm);
void BoidSwarmEntityCheckDeath(GameState * state, Entity * swarm);

#endif
