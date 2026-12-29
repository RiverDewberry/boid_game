#include "weapons.h"
#include "engine.h"

#include "weapons/boid_swarmer.h"

Weapon WeaponInit(GameState * state, WeaponType type)
{
    Weapon retval;
    retval.type = type;

    switch(type)
    {
        case BOID_SWARM:

            retval.data = malloc(sizeof(BoidSwarmer));
            *(BoidSwarmer *) retval.data = BoidSwarmerInit(state);

            break;

        default:
            break;
    }

    return retval;
}

void WeaponDeinit(Weapon weapon)
{
    switch(weapon.type)
    {
        case BOID_SWARM:

            BoidSwarmerDeinit(*(BoidSwarmer *) weapon.data);

            break;

        default:
            break;
    }

    free(weapon.data);
}

void WeaponDraw(GameState * state, Weapon weapon)
{
    switch(weapon.type)
    {
        case BOID_SWARM:

            BoidSwarmerDraw(state, (BoidSwarmer *) weapon.data);

            break;

        default:
            break;
    }
}

void WeaponTick(GameState * state, Weapon weapon)
{
    switch(weapon.type)
    {
        case BOID_SWARM:

            BoidSwarmerTick(state, (BoidSwarmer *) weapon.data);

            break;

        default:
            break;
    }
}

void WeaponMove(GameState * state, Weapon weapon, float dt)
{
    switch(weapon.type)
    {
        case BOID_SWARM:

            BoidSwarmerMove(state, (BoidSwarmer *) weapon.data, dt);

            break;

        default:
            break;
    }
}
