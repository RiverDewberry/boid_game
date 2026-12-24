#include "boidSim.h"

Entity BoidSwarmEntityInit(BoidSim sim, Team team, char autoTick, char autoDie)
{
    Entity retval;

    retval.data = malloc(sizeof(BoidSwarmEntityData));
    ((BoidSwarmEntityData *) retval.data)->autoDie = autoDie;
    ((BoidSwarmEntityData *) retval.data)->autoTick = autoTick;
    ((BoidSwarmEntityData *) retval.data)->sim = sim;

    retval.hitbox = malloc(sizeof(Hitbox));
    retval.hitbox->len = 0;
    retval.isDead = 0;
    retval.team = team;
    retval.type = BOID_SWARM_ENTITY;

    return retval;
}

void BoidSwarmEntityDeinit(Entity boidSwarm)
{
    BoidSimDeinit(*(BoidSim *)boidSwarm.data);
    free(boidSwarm.data);
}

void BoidSwarmEntityTick(GameState * state, Entity * swarm)
{
    if (((BoidSwarmEntityData *) swarm->data)->autoTick)
        BoidSimTick(&((BoidSwarmEntityData *) swarm->data)->sim);
}

void BoidSwarmEntityCheckDeath(GameState * state, Entity * swarm)
{
    if (((BoidSwarmEntityData *) swarm->data)->autoDie)
    {
        if (((BoidSwarmEntityData *) swarm->data)->sim.boidCount == 0)
            KillEntity(swarm, 1);
    }
}
