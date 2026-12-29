#include "boid.h"
#include "../engine.h"
#include "../entity_effects.h"
#include "../boid_sim.h"
#include "boidSim.h"

#include <raylib.h>
#include <stddef.h>
#include <stdlib.h>

/* macros */

#define NORMALIZE(x, y) {float l=sqrtf(x*x+y*y);if(l!=0.0f){x/=l;y/=l;}}

// move v towards t, with a maximum change of m
#define MOVE_F(v,t,m) {if(fabsf(v-t)<m)v=t;else if(v>t)v-=m;else v+=m;}

/* macros end */

Entity BoidEntityInit(
        Team team,
        EntityRef swarm,
        BoidEntityInitParams params,
        Vector2 startingPos
        )
{
    BoidEntityData * b = malloc(sizeof(BoidEntityData));

    b->area = (Rectangle) {
        .x = startingPos.x - params.dims.x * 0.5,
        .y = startingPos.y - params.dims.y * 0.5,
        .width = params.dims.x,
        .height = params.dims.y
    };

    b->hbox.len = 1;
    b->hbox.rects = &b->area;

    Boid newBoid = BoidInit(
            startingPos.x * params.scaleFactor,
            startingPos.y * params.scaleFactor,
            params.maxSpeed,
            params.maxLinearAcc,
            params.maxRadialAcc);

    b->health = params.health;
    b->maxHealth = params.health;
    b->regen = params.regen;
    b->swarm = swarm;
    b->scaleFactor = params.scaleFactor;

    b->index = AddBoid(
            &((BoidSwarmEntityData *) EntityRefToPtr(swarm)->data)->sim, newBoid);

    return (Entity) {
        .data = b,
        .team = team,
        .hitbox = &b->hbox,
        .isDead = 0,
        .type = BOID_ENTITY
    };
}
void BoidEntityDeinit(Entity entity)
{
    free(entity.data);
    return;
}

void BoidEntityTick(GameState * state, Entity * boid)
{
    BoidEntityData * b = (BoidEntityData *) boid->data;

    b->health += b->regen;
    if (b->health > b->maxHealth) b->health = b->maxHealth;

    if(EntityRefToPtr(b->swarm)->isDead != 0)
    {
        KillEntity(boid, 0);
        return;
    }
}

void BoidEntityDraw(GameState * state, Entity boid)
{
    BoidEntityData * b = (BoidEntityData *) boid.data;
    DrawRectangleRec(b->area, DARKGRAY);

    return;
}

void BoidEntityMove(GameState * state, Entity * boid, float dt)
{
    BoidEntityData * b = (BoidEntityData *) boid->data;

    BoidSim * s = &((BoidSwarmEntityData *) EntityRefToPtr(b->swarm)->data)->sim;

    BoidSimMoveAtIndex(s, b->index, dt);
    Boid bd = s->boids[b->index];

    b->area.x = bd.x / b->scaleFactor - 0.5f * b->area.width;
    b->area.y = bd.y / b->scaleFactor - 0.5f * b->area.height;

    return;
}

void BoidEntityCollide(GameState * state, Entity * boid, Entity * other)
{
    BoidEntityData * b = (BoidEntityData *) boid->data;
    BoidSim * s = &((BoidSwarmEntityData *) EntityRefToPtr(b->swarm)->data)->sim;

    if (CanDamageEntity(boid, other))
    {
        b->health -= DamageEntity(boid, other, b->health);

        if (b->health == 0.0f)
        {
            KillEntity(boid, 0);
            RemoveBoid(s, b->index);
        }
    }

    return;
}

void BoidEntityCheckDeath(GameState * state, Entity * boid)
{
    BoidEntityData * b = (BoidEntityData *) boid->data;

    if(EntityRefToPtr(b->swarm)->isDead != 0)
    {
        KillEntity(boid, 1);
        return;
    }

    BoidSim * s = &((BoidSwarmEntityData *) EntityRefToPtr(b->swarm)->data)->sim;

    if (b->health <= 0.0f)
    {
        KillEntity(boid, 1);
        RemoveBoid(s, b->index);
    }

    return;
}
