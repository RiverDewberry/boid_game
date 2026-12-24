#include "entity_effects.h"
#include "engine.h"

#include "entities/player.h"
#include "entities/runner.h"
#include "entities/boid.h"

/* macros */

#define STD_DMG(healthPtr, amount, retval) if (*healthPtr < amount) \
            { \
                retval = *healthPtr; \
                *healthPtr = 0.0f; \
            } else { \
                retval = amount; \
                *healthPtr -= amount; \
            }

/* macros end */

char CanDamageEntity(Entity * source, Entity * target)
{
    char areAllies = source->team == target->team;

    switch (source->type)
    {
        case PLAYER_ENTITY:
            break;

        case RUNNER_ENTITY:

            if (areAllies) break;

            if (target->type == PLAYER_ENTITY) return 1;
            if (target->type == RUNNER_ENTITY) return 1;
            if (target->type == BOID_ENTITY) return 1;
            break;

        case BOID_ENTITY:

            if (target->type == PLAYER_ENTITY) return 1;
            if (target->type == RUNNER_ENTITY) return 1;
            if (target->type == BOID_ENTITY) return 1;
            break;

        case BOID_SWARM_ENTITY:
            break;
    }

    return 0;
}

float DamageEntity(Entity * source, Entity * target, float amount)
{
    float * healthPtr;
    float retval = 0.0f;
    switch (target->type)
    {
        case PLAYER_ENTITY:
            
            healthPtr = &((PlayerData *) target->data)->health;
            STD_DMG(healthPtr, amount, retval);

            break;

        case RUNNER_ENTITY:

            healthPtr = &((RunnerData *) target->data)->health;
            STD_DMG(healthPtr, amount, retval);

            break;

        case BOID_ENTITY:

            healthPtr = &((BoidEntityData *) target->data)->health;
            STD_DMG(healthPtr, amount, retval);

            break;

        case BOID_SWARM_ENTITY:
            break;
    }

    return retval;
}
