#include "boid_swarmer.h"

#include "../keybind.h"

#include "../boid_sim.h"
#include "../engine.h"
#include "../entities/player.h"
#include "../entities/boid.h"

#include <math.h>
#include <raylib.h>

BoidSwarmer BoidSwarmerInit()
{
    BoidSwarmer retval;

    retval.maxBoids = 20;
    retval.damage = 5;
    retval.spawnRate = 100;
    retval.timeSinceLastSpawn = 0;

    retval.theta = 0.0f;
    retval.r = 25.0f;

    retval.velocity.x = 0.0f;
    retval.velocity.y = 0.0f;

    retval.sim = BoidSimInit(20, 10);

    retval.sim.goalX = 250.0f;
    retval.sim.goalY = 250.0f;

    return retval;
}

void BoidSwarmerDenit(BoidSwarmer swarmer)
{
    BoidSimDeinit(swarmer.sim);
}

void BoidSwarmerDraw(GameState * state, BoidSwarmer * swarmer)
{
    Rectangle r1 = (Rectangle) {
        .x = swarmer->sim.goalX - 7.5f,
        .y = swarmer->sim.goalY - 1.0f,
        .width = 15.0f,
        .height = 2.0f
    };

    Rectangle r2 = (Rectangle) {
        .x = swarmer->sim.goalX - 1.0f,
        .y = swarmer->sim.goalY - 7.5f,
        .width = 2.0f,
        .height = 15.0f
    };

    DrawRectangleRec(r1, GRAY);
    DrawRectangleRec(r2, GRAY);
}

void BoidSwarmerTick(GameState * state, BoidSwarmer * swarmer)
{
    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;

    if (swarmer->sim.boidCount != swarmer->maxBoids)
    {
        swarmer->timeSinceLastSpawn++;
        
        if (swarmer->timeSinceLastSpawn == swarmer->spawnRate)
        {
            BoidEntityInitParams initParams;
            initParams.maxRadialAcc = 1.0f;
            initParams.maxLinearAcc = 1.0f;
            initParams.maxSpeed = 5.0f;
            initParams.dims.x = 5.0f;
            initParams.dims.y = 5.0f;
            initParams.health = 5.0f;

            Vector2 playerCenter;
            playerCenter.x = p->area.x + 0.5f * p->area.width;
            playerCenter.y = p->area.y + 0.5f * p->area.height;

            Entity newBoid = BoidEntityInit(
                    PLAYER_TEAM,
                    &swarmer->sim,
                    initParams,
                    playerCenter
                    );
            
            AddEntity(&state->playerTeam, newBoid);

            swarmer->timeSinceLastSpawn = 0;
        }
    }

    swarmer->velocity.x = 0.0f;
    swarmer->velocity.y = 0.0f;

    if (IS_PRESSED(state->shootKey.keyinfo))
    {
        swarmer->r = 0.0f;
    }

    if (IS_DOWN(state->shootKey.keyinfo))
    {
        if (p->velocity.x != 0.0f || p->velocity.y != 0.0f)
        {
            swarmer->theta = atan2f(p->velocity.y, p->velocity.x);
        }

        swarmer->r += 0.5f + fmaxf(0.0f, 5.5f - swarmer->r * 0.02f);
        if (swarmer->r > 350.0f) swarmer->r = 350.0f;

        Vector2 target;
        target.x = cosf(swarmer->theta) * swarmer->r + p->area.x + 0.5f * p->area.width;
        target.y = sinf(swarmer->theta) * swarmer->r + p->area.y + 0.5f * p->area.height;

        swarmer->velocity.x = target.x - swarmer->sim.goalX;
        swarmer->velocity.y = target.y - swarmer->sim.goalY;
    }

    BoidSimTick(&swarmer->sim);
}

void BoidSwarmerMove(GameState * state, BoidSwarmer * swarmer, float dt)
{
    swarmer->sim.goalX += swarmer->velocity.x * dt * 0.45f;
    swarmer->sim.goalY += swarmer->velocity.y * dt * 0.45f;

    if (swarmer->sim.goalX > 500.0f) swarmer->sim.goalX = 500.0f;
    if (swarmer->sim.goalX < 0.0f) swarmer->sim.goalX = 0.0f;
    if (swarmer->sim.goalY > 500.0f) swarmer->sim.goalY = 500.0f;
    if (swarmer->sim.goalY < 0.0f) swarmer->sim.goalY = 0.0f;
}
