#include "runner.h"
#include "../engine.h"
#include "../entity_effects.h"

#include <raylib.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>

/* macros */

#define NORMALIZE(x, y) {float l=sqrtf(x*x+y*y);if(l!=0.0f){x/=l;y/=l;}}

// move v towards t, with a maximum change of m
#define MOVE_F(v,t,m) {if(fabsf(v-t)<m)v=t;else if(v>t)v-=m;else v+=m;}

/* macros end */

Entity RunnerInit(
        EntityRef target,
        RunnerInitParams params,
        Vector2 startingPos
        )
{
    RunnerData * r = malloc(sizeof(RunnerData));

    r->area = (Rectangle) {
        .x = startingPos.x - params.dims.x * 0.5,
        .y = startingPos.y - params.dims.y * 0.5,
        .width = params.dims.x,
        .height = params.dims.y
    };

    r->hbox.len = 1;
    r->hbox.rects = &r->area;

    r->maxSpeed = params.maxSpeed;
    r->maxLinearAcc = params.maxLinearAcc;
    r->maxRadialAcc = params.maxRadialAcc;

    r->health = params.health;

    return (Entity) {
        .data = r,
        .team = ENEMY_TEAM,
        .hitbox = NULL,
        .isDead = 0,
        .type = RUNNER_ENTITY
    };
}
void RunnerDeinit(Entity entity)
{
    free(entity.data);
    return;
}

void RunnerDraw(GameState * state, Entity runner)
{
    RunnerData * r = (RunnerData *) runner.data;
    DrawRectangleRec(r->area, MAROON);
    return;
}

void RunnerMove(GameState * state, Entity * runner, float dt)
{
    RunnerData * r = (RunnerData *) runner->data;

    r->area.x += cosf(r->theta) * r->speed * dt;
    r->area.y += sinf(r->theta) * r->speed * dt;

    return;
}

void RunnerTick(GameState * state, Entity * runner)
{
    RunnerData * r = (RunnerData *) runner->data;
    Entity * t = EntityRefToPtr(r->target);

    if (t->hitbox->len == 0) return;

    float diffX = t->hitbox->rects->x + 0.5 * t->hitbox->rects->width -
        r->area.x - 0.5 * r->area.width;
    float diffY = t->hitbox->rects->y + 0.5 * t->hitbox->rects->height -
        r->area.y - 0.5 * r->area.height;

    NORMALIZE(diffX, diffY);

    float targetTheta = atan2f(diffY, diffX);

    if (fabsf(targetTheta - r->theta) > 3.1415926f)
    {
        if (targetTheta < r->theta) targetTheta += 3.1415926f * 2;
        else r->theta += 3.1415926f * 2;
    }

    MOVE_F(r->theta, targetTheta, r->maxRadialAcc);

    if (r->theta > 3.1415926f) r->theta -= 3.1415926f * 2;
    else if (r->theta < -3.1415926f) r->theta += 3.1415926f * 2;

    float targetSpeed = r->maxSpeed * (diffX * cosf(r->theta) + diffY * sinf(r->theta));

    MOVE_F(r->speed, targetSpeed, r->maxLinearAcc);

    return;
}

void RunnerCollide(GameState * state, Entity * runner, Entity * other)
{
    RunnerData * r = (RunnerData *) runner->data;

    if (CanDamageEntity(runner, other))
    {
        r->health -= DamageEntity(runner, other, r->health);

        if (r->health == 0.0f) KillEntity(runner, 0);
    } else if (other->type == RUNNER_ENTITY)
    {
        RunnerData * o = (RunnerData *) other->data;
        
        if (EntityRefToPtr(o->target) == EntityRefToPtr(r->target))
        {
            if ((size_t) o > (size_t) r) return;

            RunnerData new;

            new.health = o->health + r->health;
            new.theta = r->theta;
            new.speed = fmin(r->speed, o->speed);
            new.maxLinearAcc = fmax(o->maxLinearAcc, r->maxLinearAcc) + 0.25 * fmin(o->maxLinearAcc, r->maxLinearAcc);
            new.maxRadialAcc = fmax(o->maxRadialAcc, r->maxRadialAcc) + 0.25 * fmin(o->maxRadialAcc, r->maxRadialAcc);
            new.target = r->target;

            float newWidth = fmax(o->area.width, r->area.width) + 0.25 * fmin(o->area.width, r->area.width);
            float newHeight = fmax(o->area.height, r->area.height) + 0.25 * fmin(o->area.height, r->area.height);

            float newX = 0.5f * o->area.x + 0.25f * o->area.width + 0.5f * r->area.x + 0.25f * r->area.width;
            float newY = 0.5f * o->area.y + 0.25f * o->area.height + 0.5f * r->area.y + 0.25f * r->area.height;

            new.area = (Rectangle) {
                .x = newX,
                .y = newY,
                .width = newWidth,
                .height = newHeight
            };

            new.hbox.len = 1;
            
            *r = new;

            r->hbox.rects = &r->area;

            KillEntity(other, 0);
        }
    }

    return;
}

void RunnerCheckDeath(GameState * state, Entity * runner)
{
    RunnerData * r = (RunnerData *) runner->data;
    if (EntityRefToPtr(r->target)->isDead || r->health <= 0.0f)
    {
        KillEntity(runner, 1);
    }

    return;
}
