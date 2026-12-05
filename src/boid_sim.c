#include "boid_sim.h"

#include <err.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>

/* unexposed functions */

void TickBoid(BoidSim * sim, size_t index);

void AccelerateBoid(
        Boid * boid,
        float targetDx,
        float targetDy,
        float maxAcc,
        float maxVelocity
        );

float BoidDist(Boid one, Boid two);

/* unexposed functions end */

/* macros */

#define NORMALIZE(x, y) {float l=sqrtf(x*x+y*y);if(l!=0.0f){x/=l;y/=l;}};

/* macros end */

Boid BoidInit(float x, float y)
{
    return (Boid) {.x = x, .y = y, .dx = 0.0f, .dy = 0.0f};
}

BoidSim BoidSimInit(size_t initalCapacity, size_t resizeChunkSize)
{
    BoidSim retval;
    retval.boids = malloc(sizeof(Boid) * initalCapacity);
    retval.boidLookup = malloc(sizeof(size_t) * initalCapacity);

    if (retval.boids == NULL || retval.boidLookup == NULL) err(
            EXIT_FAILURE,
            "BoidSim failed to init with .boidCapacity = %lu\n",
            initalCapacity
       );

    for (size_t i = 0; i < initalCapacity; i++) retval.boidLookup[i] = i;

    retval.boidCapacity = initalCapacity;
    retval.boidCount = 0;
    retval.resizeChunkSize = resizeChunkSize;

    return retval;
}

void BoidSimRun(float dt, float tickSpeed, float * totalTime, BoidSim * sim);

void BoidSimTick(float dt, BoidSim * sim)
{
    // apply direction vecs
    for (
            size_t i = 0, index = sim->boidLookup[0];
            i < sim->boidCount; i++,
            index = sim->boidLookup[i]
        )
    {
        sim->boids[index].x += sim->boids[index].dx * dt;
        sim->boids[index].y += sim->boids[index].dy * dt;
    }

    // calculate new direction vecs
    for (
            size_t i = 0, index = sim->boidLookup[0];
            i < sim->boidCount; i++,
            index = sim->boidLookup[i]
        )
    {
        TickBoid(sim, index);
    }
}

void BoidSimDeinit(BoidSim sim)
{
    free(sim.boidLookup);
    free(sim.boids);
}

size_t AddBoid(BoidSim * sim, Boid boid)
{
    if (sim->boidCapacity <= sim->boidCount)
    {
        size_t newCapacity = sim->boidCapacity + sim->resizeChunkSize;
        Boid * newBoids = malloc(sizeof(Boid) * newCapacity);
        size_t * newBoidLookup = malloc(sizeof(size_t) * newCapacity);

        if (newBoids == NULL || newBoidLookup == NULL) err(
                EXIT_FAILURE,
                "BoidSim failed to resize to .boidCapacity = %lu\n",
                newCapacity
                );

        for (size_t i = 0; i < sim->boidCapacity; i++)
        {
            newBoids[i] = sim->boids[i];
            newBoidLookup[i] = sim->boidLookup[i];
        }

        for (size_t i = 0; i < sim->resizeChunkSize; i++)
        {
            newBoidLookup[i + sim->boidCapacity] = i + sim->boidCapacity;
        }

        free(sim->boids);
        free(sim->boidLookup);

        sim->boids = newBoids;
        sim->boidLookup = newBoidLookup;
        sim->boidCapacity = newCapacity;
    }

    size_t boidId = sim->boidLookup[sim->boidCount];
    sim->boids[boidId] = boid;
    sim->boidCount++;
    return boidId;
}

void RemoveBoid(BoidSim * sim, size_t lookUpId)
{
    sim->boidCount--;

    sim->boidLookup[lookUpId] ^= sim->boidLookup[sim->boidCount];
    sim->boidLookup[sim->boidCount] ^= sim->boidLookup[lookUpId];
    sim->boidLookup[lookUpId] ^= sim->boidLookup[sim->boidCount];
}

Boid GetBoid(BoidSim sim, size_t lookUpId)
{
    return sim.boids[lookUpId];
}

void SetBoid(BoidSim * sim, size_t lookUpId, Boid boid)
{
    sim->boids[lookUpId] = boid;
}

/* unexposed function defs */

void TickBoid(BoidSim * sim, size_t index)
{

    const float BOID_GOAL_ACC = 0.25f;
    const float BOID_SEPERATION_ACC = 5.0f;
    const float BOID_MIMIC_ACC = 5.0f;
    const float BOID_NEARBY_RADIUS = 100.0f;
    const float BOID_MAX_V = 10.0f;

    float goalDx = sim->goalX - sim->boids[index].x;
    float goalDy = sim->goalY - sim->boids[index].y;

    AccelerateBoid(
            sim->boids+index,
            goalDx,
            goalDy,
            BOID_GOAL_ACC,
            BOID_MAX_V);

    float avoidDx = 0.0f;
    float avoidDy = 0.0f;

    float mimicDx = 0.0f;
    float mimicDy = 0.0f;

    for (
            size_t i = 0, jndex = sim->boidLookup[0];
            i < sim->boidCount; i++,
            jndex = sim->boidLookup[i]
        )
    {
        if (index == jndex) continue;
        
        Boid other = sim->boids[jndex];
        float dist = BoidDist(sim->boids[index], other);

        if (dist > BOID_NEARBY_RADIUS && dist != 0.0f)
        {
            float dx = sim->boids[index].x - other.x;
            float dy = sim->boids[index].y - other.y;

            NORMALIZE(dx, dy);

            dx /= dist;
            dy /= dist;

            mimicDx += other.dx;
            mimicDy += other.dy;
        }
    }

    if (avoidDx != 0.0f || avoidDy != 0.0f)
    {
        NORMALIZE(avoidDx, avoidDy);
        avoidDx *= BOID_MAX_V;
        avoidDy *= BOID_MAX_V;

        NORMALIZE(mimicDx, mimicDy);
        mimicDx *= BOID_MAX_V;
        mimicDy *= BOID_MAX_V;

        AccelerateBoid(
                sim->boids+index,
                avoidDx,
                avoidDy,
                BOID_SEPERATION_ACC,
                BOID_MAX_V);

        AccelerateBoid(
                sim->boids+index,
                mimicDx,
                mimicDy,
                BOID_MIMIC_ACC,
                BOID_MAX_V);
    }
}

void AccelerateBoid(
        Boid * boid,
        float targetDx,
        float targetDy,
        float maxAcc,
        float maxVelocity
        )
{
    if (sqrtf(targetDx*targetDx+targetDy*targetDy) > maxVelocity)
    {
        NORMALIZE(targetDx, targetDy);
        targetDx *= maxVelocity;
        targetDy *= maxVelocity;
    }

    float dxDiff = targetDx - boid->dx;
    float dyDiff = targetDy - boid->dy;

    NORMALIZE(dxDiff, dyDiff);

    if (sqrtf(dxDiff*dxDiff+dyDiff*dyDiff) > maxAcc)
    {
        boid->dx = boid->dx + maxAcc * dxDiff;
        boid->dy = boid->dy + maxAcc * dyDiff;
    } else {
        boid->dx = targetDx;
        boid->dy = targetDy;
    }
}

float BoidDist(Boid one, Boid two)
{
    float xDist = one.x - two.x;
    float yDist = one.y - two.y;
    return sqrtf(xDist * xDist + yDist * yDist);
}

/* unexposed function defs end */
