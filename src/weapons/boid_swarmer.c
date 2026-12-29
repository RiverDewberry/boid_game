#include "boid_swarmer.h"

#include "../keybind.h"

#include "../boid_sim.h"
#include "../engine.h"
#include "../entities/player.h"
#include "../entities/boid.h"
#include "../entities/boidSim.h"

#include <math.h>
#include <raylib.h>

BoidSwarmer BoidSwarmerInit(GameState * state)
{
    BoidSwarmer retval;

    retval.maxBoids = 40;
    retval.damage = 1.0f;
    retval.size = 1.0f;
    retval.speed = 1.0f;
    retval.regen = 1.0f;
    retval.spawnRate = 180;
    retval.timeSinceLastSpawn = 0;

    retval.scaleFactor = 3.0f;
    retval.theta = 0.0f;
    retval.r = 0.0f;

    retval.velocity.x = 0.0f;
    retval.velocity.y = 0.0f;

    BoidSim sim = BoidSimInit(20, 10);

    sim.goalX = 250.0f;
    sim.goalY = 250.0f;

    Entity swarm = BoidSwarmEntityInit(sim, PLAYER_TEAM, 0, 0);
    retval.sim = EntityRefInit(state,
            state->playerTeam.entities + AddEntity(&state->playerTeam, swarm));

    return retval;
}

void BoidSwarmerDeinit(BoidSwarmer swarmer)
{
    KillEntity(EntityRefToPtr(swarmer.sim), 0);
}

void BoidSwarmerDraw(GameState * state, BoidSwarmer * swarmer)
{
    BoidSim sim = ((BoidSwarmEntityData *) EntityRefToPtr(swarmer->sim)->data)->sim;

    Rectangle r1 = (Rectangle) {
        .x = sim.goalX - 7.5f,
        .y = sim.goalY - 1.0f,
        .width = 15.0f,
        .height = 2.0f
    };

    Rectangle r2 = (Rectangle) {
        .x = sim.goalX - 1.0f,
        .y = sim.goalY - 7.5f,
        .width = 2.0f,
        .height = 15.0f
    };

    DrawRectangleRec(r1, IsKeyDown(state->shootKey.key) ? BLUE : GRAY);
    DrawRectangleRec(r2, IsKeyDown(state->shootKey.key) ? BLUE : GRAY);
}

void BoidSwarmerTick(GameState * state, BoidSwarmer * swarmer)
{
    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;
    BoidSim * sim = &((BoidSwarmEntityData *) EntityRefToPtr(swarmer->sim)->data)->sim;

    if (sim->boidCount != swarmer->maxBoids)
    {
        swarmer->timeSinceLastSpawn++;

        if (sqrtf(p->velocity.x*p->velocity.x+p->velocity.y*p->velocity.y) < 2.0f)
        {
            swarmer->timeSinceLastSpawn++;
        }
        
        if (swarmer->timeSinceLastSpawn >= swarmer->spawnRate /*&& IS_DOWN(state->shootKey.keyinfo)*/)
        {
            BoidEntityInitParams initParams;
            initParams.maxRadialAcc = 3.0f;
            initParams.maxLinearAcc = 5.0f;
            initParams.maxSpeed = 15.0f * swarmer->speed;
            initParams.dims.x = 4.0f * swarmer->size;
            initParams.dims.y = 4.0f * swarmer-> size;
            initParams.health = 3.5f * swarmer->damage;
            initParams.regen = 0.001f * swarmer->regen;
            initParams.scaleFactor = swarmer->scaleFactor;

            Vector2 playerCenter;
            playerCenter.x = p->area.x + 0.5f * p->area.width;
            playerCenter.y = p->area.y + 0.5f * p->area.height;

            Entity newBoid = BoidEntityInit(
                    PLAYER_TEAM,
                    swarmer->sim,
                    initParams,
                    playerCenter
                    );
            
            AddEntity(&state->playerTeam, newBoid);

            swarmer->timeSinceLastSpawn = 0;
        }
    }

    swarmer->velocity.x = 0.0f;
    swarmer->velocity.y = 0.0f;

    if (IS_DOWN(state->shootKey.keyinfo))
    {
        if (p->velocity.x != 0.0f || p->velocity.y != 0.0f)
        {
            swarmer->theta = atan2f(p->velocity.y, p->velocity.x);
        }

        swarmer->r += 0.5f + fmaxf(0.0f, 5.5f - swarmer->r * 0.02f);
        if (swarmer->r > 350.0f) swarmer->r = 350.0f;

        //Vector2 target;
        //target.x = cosf(swarmer->theta) * swarmer->r + p->area.x + 0.5f * p->area.width;
        //target.y = sinf(swarmer->theta) * swarmer->r + p->area.y + 0.5f * p->area.height;

        //swarmer->velocity.x = target.x - swarmer->sim.goalX;
        //swarmer->velocity.y = target.y - swarmer->sim.goalY;

        //swarmer->velocity.x = p->velocity.x;
        //swarmer->velocity.y = p->velocity.y;
    }

    sim->goalX *= swarmer->scaleFactor;
    sim->goalY *= swarmer->scaleFactor;
    BoidSimTick(sim);
    sim->goalX /= swarmer->scaleFactor;
    sim->goalY /= swarmer->scaleFactor;
}

void BoidSwarmerMove(GameState * state, BoidSwarmer * swarmer, float dt)
{
    BoidSim * sim = &((BoidSwarmEntityData *) EntityRefToPtr(swarmer->sim)->data)->sim;
    //swarmer->sim.goalX += swarmer->velocity.x * dt * 0.45f;
    //swarmer->sim.goalY += swarmer->velocity.y * dt * 0.45f;

    //sim->goalX += swarmer->velocity.x * dt * 3.5f;
    //sim->goalY += swarmer->velocity.y * dt * 3.5f;

    Vector2 mousePos = GetScreenToWorld2D(GetMousePosition(), state->cam);
    sim->goalX = mousePos.x;
    sim->goalY = mousePos.y;

    ((PlayerData *) EntityRefToPtr(state->playerRef)->data)->area.x -= swarmer->velocity.x * dt;
    ((PlayerData *) EntityRefToPtr(state->playerRef)->data)->area.y -= swarmer->velocity.y * dt;

    if (sim->goalX > 500.0f) sim->goalX = 500.0f;
    if (sim->goalX < 0.0f) sim->goalX = 0.0f;
    if (sim->goalY > 500.0f) sim->goalY = 500.0f;
    if (sim->goalY < 0.0f) sim->goalY = 0.0f;
}
