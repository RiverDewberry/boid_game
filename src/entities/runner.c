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

    r->target = target;

    r->hbox.len = 1;
    r->hbox.rects = &r->area;

    r->maxSpeed = params.maxSpeed;
    r->maxLinearAcc = params.maxLinearAcc;
    r->maxRadialAcc = params.maxRadialAcc;

    r->health = params.health;

    r->merging = 0;

    r->speed = 0.0f;
    r->theta = (float) ((float)rand()/(float)((float)RAND_MAX/3.141592f))*2.0f - 3.141592f;

    return (Entity) {
        .data = r,
        .team = ENEMY_TEAM,
        .hitbox = &r->hbox,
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

    float relativeSpeed = r->speed / r->maxSpeed;

    Vector2 rCenter;
    rCenter.x = r->area.x + 0.5f * r->area.width;
    rCenter.y = r->area.y + 0.5f * r->area.height;

    float dx = cosf(r->theta);
    float dy = sinf(r->theta);
    float tdx = cosf(r->theta + 3.1415926f * 0.5f);
    float tdy = sinf(r->theta + 3.1415926f * 0.5f);

    Vector2 p1;
    Vector2 p2;
    Vector2 p3;
    Vector2 p4;

    p1.x = 0.5f * r->area.width * dx * (0.5f * relativeSpeed + 0.5f) + rCenter.x;
    p1.y = 0.5f * r->area.height * dy * (0.5f * relativeSpeed + 0.5f) + rCenter.y;
    p2.x = 0.5f * r->area.width * dx * (0.5f * relativeSpeed - 0.5f) + rCenter.x;
    p2.y = 0.5f * r->area.height * dy * (0.5f * relativeSpeed - 0.5f) + rCenter.y;
    p3.x = 0.5f * r->area.width * tdx * 0.4f + rCenter.x;
    p3.y = 0.5f * r->area.height * tdy * 0.4f + rCenter.y;
    p4.x = 0.5f * r->area.width * tdx * -0.4f + rCenter.x;
    p4.y = 0.5f * r->area.height * tdy * -0.4f + rCenter.y;

    DrawTriangle(p1, p2, p3, PINK);
    DrawTriangle(p1, p4, p2, PINK);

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

    //printf("x:%f y:%f, w:%f h:%f\n", r->area.x, r->area.y, r->area.width, r->area.height);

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

        if (r->health == 0.0f)
        {
            KillEntity(runner, 0);
        }

    } else if (other->type == RUNNER_ENTITY)
    {
        RunnerData * o = (RunnerData *) other->data;
        
        if (EntityRefToPtr(o->target) == EntityRefToPtr(r->target))
        {
            if (r->health < o->health) return;
            if (r->merging || o->merging) return;

            r->health = o->health + r->health;
            r->theta = r->theta;
            r->speed = fmin(r->speed, o->speed);
            r->maxLinearAcc = fmax(o->maxLinearAcc, r->maxLinearAcc) + 0.25 * fmin(o->maxLinearAcc, r->maxLinearAcc);
            r->maxRadialAcc = fmax(o->maxRadialAcc, r->maxRadialAcc) + 0.25 * fmin(o->maxRadialAcc, r->maxRadialAcc);
            r->maxSpeed = fmax(o->maxSpeed, r->maxSpeed) + 0.25 * fmin(o->maxSpeed, r->maxSpeed);

            float newWidth = fmax(o->area.width, r->area.width) + 0.25 * fmin(o->area.width, r->area.width);
            float newHeight = fmax(o->area.height, r->area.height) + 0.25 * fmin(o->area.height, r->area.height);

            float newX = r->area.x - 0.5f * r->area.width;
            float newY = r->area.y - 0.5f * r->area.height;

            r->area = (Rectangle) {
                .x = newX + 0.5f * newWidth,
                .y = newY + 0.5f * newHeight,
                .width = newWidth,
                .height = newHeight
            };

            o->merging = 1;
        }
    }

    return;
}

void RunnerCheckDeath(GameState * state, Entity * runner)
{
    RunnerData * r = (RunnerData *) runner->data;
    if (EntityRefToPtr(r->target)->isDead || r->health <= 0.0f || r->merging == 1)
    {
        KillEntity(runner, 1);
    }

    return;
}
