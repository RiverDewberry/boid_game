#include "boid_sim.h"
#include <raylib.h>

#include <err.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>

/* unexposed functions */

void AccelerateBoid(
        Boid * boid,
        float targetDx,
        float targetDy,
        float maxAcc,
        float maxVelocity
        );

void SteerBoidTowardsPoint(
        Boid * boid,
        float targetX,
        float targetY,
        float maxR,
        float maxDr,
        float maxDTheta
        );

void SteerBoidTowardsAngle(
        Boid * boid,
        float targetTheta,
        float maxDTheta
        );

void SteerBoidAwayFromPoint(
        Boid * boid,
        float targetX,
        float targetY,
        float maxR,
        float maxDr,
        float maxDTheta
        );

void MoveBoidPrecise(
        Boid * boid,
        float targetX,
        float targetY,
        float maxVelocity
        );

float BoidDist(Boid one, Boid two);

/* unexposed functions end */

/* macros */

#define NORMALIZE(x, y) {float l=sqrtf(x*x+y*y);if(l!=0.0f){x/=l;y/=l;}}

// move v towards t, with a maximum change of m
#define MOVE_F(v,t,m) {if(fabsf(v-t)<m)v=t;else if(v>t)v-=m;else v+=m;}

/* macros end */

Boid BoidInit(float x, float y, float maxSpeed, float linearAcc, float radAcc)
{
    return (Boid) {
        .x = x,
        .y = y,
        .dx = 0.0f,
        .dy = 0.0f,
        .r = 0.0f,
        .theta = (float) ((float)rand()/(float)((float)RAND_MAX/3.141592f))*2.0f - 3.141592f,
        .maxSpeed = maxSpeed,
        .maxLinearAcc = linearAcc,
        .maxRadialAcc = radAcc};
}

BoidSim BoidSimInit(size_t initalCapacity, size_t resizeChunkSize)
{
    BoidSim retval;
    retval.boids = malloc(sizeof(Boid) * initalCapacity);
    retval.boidLookup = malloc(sizeof(size_t) * initalCapacity);
    retval.boidLookupInverse = malloc(sizeof(size_t) * initalCapacity);

    if (
            retval.boids == NULL ||
            retval.boidLookup == NULL ||
            retval.boidLookupInverse == NULL
       ) err(
           EXIT_FAILURE,
           "BoidSim failed to init with .boidCapacity = %lu\n",
           initalCapacity
           );

    for (size_t i = 0; i < initalCapacity; i++) retval.boidLookup[i] = i;
    for (size_t i = 0; i < initalCapacity; i++) retval.boidLookupInverse[i] = i;

    retval.boidCapacity = initalCapacity;
    retval.boidCount = 0;
    retval.resizeChunkSize = resizeChunkSize;

    return retval;
}

void BoidSimMove(BoidSim * sim, float dt)
{
    // apply direction vecs
    for (
            size_t i = 0, index = sim->boidLookup[0];
            i < sim->boidCount; i++,
            index = sim->boidLookup[i]
        )
    {
        Boid boid = sim->boids[index];
        sim->boids[index].x += (boid.dx + cosf(boid.theta) * boid.r) * dt;
        sim->boids[index].y += (boid.dy + sinf(boid.theta) * boid.r) * dt;
    }
}

void BoidSimMoveAtIndex(BoidSim * sim, size_t index, float dt)
{
    Boid boid = sim->boids[index];
    sim->boids[index].x += (boid.dx + cosf(boid.theta) * boid.r) * dt;
    sim->boids[index].y += (boid.dy + sinf(boid.theta) * boid.r) * dt;
}

void BoidSimTick(BoidSim * sim)
{

    for (
            size_t i = 0, index = sim->boidLookup[0];
            i < sim->boidCount; i++,
            index = sim->boidLookup[i]
        )
    {
        sim->boids[index].oldTheta = sim->boids[index].theta;
    }

    // calculate new direction vecs
    for (
            size_t i = 0, index = sim->boidLookup[0];
            i < sim->boidCount; i++,
            index = sim->boidLookup[i]
        )
    {

        SteerBoidTowardsPoint(
                sim->boids + index,
                sim->goalX,
                sim->goalY,
                sim->boids[index].maxSpeed,
                0.095f * sim->boids[index].maxLinearAcc,
                0.095f * sim->boids[index].maxRadialAcc);

        float goalDistX = sim->boids[index].x - sim->goalX;
        float goalDistY = sim->boids[index].y - sim->goalY;
        float goalDist = sqrtf(goalDistX*goalDistX+goalDistY*goalDistY);


        float centerX = sim->boids[index].x;
        float centerY = sim->boids[index].y;
        float localThetaX = cosf(sim->boids[index].oldTheta);
        float localThetaY = sinf(sim->boids[index].oldTheta);
        int nearbyBoids = 0;

        for (
                size_t j = 0, jndex = sim->boidLookup[0];
                j < sim->boidCount; j++,
                jndex = sim->boidLookup[j]
            )
        {
            if (index == jndex) continue;

            float dist = BoidDist(sim->boids[index], sim->boids[jndex]);

            if (dist < 25.0f + 0.01f * goalDist)
            {
                SteerBoidAwayFromPoint(
                        sim->boids + index,
                        sim->boids[jndex].x,
                        sim->boids[jndex].y,
                        sim->boids[index].maxSpeed,
                        0.0f,
                        0.02f * 25.0f / fmaxf(dist, 1.0f));
            }

            if (dist < 150.0f)
            {
                centerX += sim->boids[jndex].x;
                centerY += sim->boids[jndex].y;
                localThetaX += cosf(sim->boids[jndex].oldTheta);
                localThetaY += sinf(sim->boids[jndex].oldTheta);
                nearbyBoids++;
            }
        }

        if (nearbyBoids != 0)
        {
            MoveBoidPrecise(
                    sim->boids + index,
                    centerX / nearbyBoids,
                    centerY / nearbyBoids,
                    0.15f / nearbyBoids
                    );

            if (localThetaX != 0.0f || localThetaY != 0.0f)
            {
                SteerBoidTowardsAngle(
                        sim->boids + index,
                        atan2f(localThetaY, localThetaX),
                        0.075f * sim->boids[index].maxRadialAcc
                        );
            }
        }
    }
}

void BoidSimDeinit(BoidSim sim)
{
    free(sim.boidLookup);
    free(sim.boidLookupInverse);
    free(sim.boids);
}

size_t AddBoid(BoidSim * sim, Boid boid)
{
    if (sim->boidCapacity <= sim->boidCount)
    {
        size_t newCapacity = sim->boidCapacity + sim->resizeChunkSize;
        Boid * newBoids = malloc(sizeof(Boid) * newCapacity);
        size_t * newBoidLookup = malloc(sizeof(size_t) * newCapacity);
        size_t * newBoidLookupInverse = malloc(sizeof(size_t) * newCapacity);

        if (
                newBoids == NULL ||
                newBoidLookup == NULL ||
                newBoidLookupInverse == NULL
           ) err(
               EXIT_FAILURE,
               "BoidSim failed to resize to .boidCapacity = %lu\n",
               newCapacity
               );

        for (size_t i = 0; i < sim->boidCapacity; i++)
        {
            newBoids[i] = sim->boids[i];
            newBoidLookup[i] = sim->boidLookup[i];
            newBoidLookupInverse[i] = sim->boidLookupInverse[i];
        }

        for (size_t i = 0; i < sim->resizeChunkSize; i++)
        {
            newBoidLookup[i + sim->boidCapacity] = i + sim->boidCapacity;
            newBoidLookupInverse[i + sim->boidCapacity] = i + sim->boidCapacity;
        }

        free(sim->boids);
        free(sim->boidLookup);
        free(sim->boidLookupInverse);

        sim->boids = newBoids;
        sim->boidLookup = newBoidLookup;
        sim->boidLookupInverse = newBoidLookupInverse;
        sim->boidCapacity = newCapacity;
    }

    size_t boidId = sim->boidLookup[sim->boidCount];
    sim->boidLookupInverse[boidId] = sim->boidCount;
    sim->boids[boidId] = boid;
    sim->boidCount++;
    return boidId;
}

void RemoveBoid(BoidSim * sim, size_t index)
{
    RemoveBoidWithLookup(sim, sim->boidLookupInverse[index]);
}

void RemoveBoidWithLookup(BoidSim * sim, size_t lookUpIndex)
{
    sim->boidCount--;

    if (lookUpIndex == sim->boidCount) return;

    sim->boidLookupInverse[sim->boidLookup[sim->boidCount]] = lookUpIndex;

    sim->boidLookup[lookUpIndex] ^= sim->boidLookup[sim->boidCount];
    sim->boidLookup[sim->boidCount] ^= sim->boidLookup[lookUpIndex];
    sim->boidLookup[lookUpIndex] ^= sim->boidLookup[sim->boidCount];
}

/* unexposed function defs */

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

void SteerBoidTowardsPoint(
        Boid * boid,
        float targetX,
        float targetY,
        float maxR,
        float maxDr,
        float maxDTheta
        )
{
    float diffX = targetX - boid->x;
    float diffY = targetY - boid->y;

    NORMALIZE(diffX, diffY);

    float targetTheta = atan2f(diffY, diffX);

    if (fabsf(targetTheta-boid->theta) > 3.1415926f)
    {
        if (targetTheta < boid->theta) targetTheta += 3.1415926f * 2;
        else boid->theta += 3.1415926f * 2;
    }

    MOVE_F(boid->theta, targetTheta, maxDTheta);

    if (boid->theta > 3.1415926f) boid->theta -= 3.1415926f * 2;
    else if (boid->theta < -3.1415926f) boid->theta += 3.1415926f * 2;

    MOVE_F(boid->r, maxR, maxDr);
}

void SteerBoidTowardsAngle(
        Boid * boid,
        float targetTheta,
        float maxDTheta
        )
{
    if (fabsf(targetTheta-boid->theta) > 3.1415926f)
    {
        if (targetTheta < boid->theta) targetTheta += 3.1415926f * 2;
        else boid->theta += 3.1415926f * 2;
    }

    MOVE_F(boid->theta, targetTheta, maxDTheta);

    if (boid->theta > 3.1415926f) boid->theta -= 3.1415926f * 2;
    else if (boid->theta < -3.1415926f) boid->theta += 3.1415926f * 2;
}

void SteerBoidAwayFromPoint(
        Boid * boid,
        float targetX,
        float targetY,
        float maxR,
        float maxDr,
        float maxDTheta
        )
{
    float diffX = boid->x - targetX;
    float diffY = boid->y - targetY;

    NORMALIZE(diffX, diffY);

    float targetTheta = atan2f(diffY, diffX);

    if (fabsf(targetTheta-boid->theta) > 3.1415926f)
    {
        if (targetTheta < boid->theta) targetTheta += 3.1415926f * 2;
        else boid->theta += 3.1415926f * 2;
    }

    MOVE_F(boid->theta, targetTheta, maxDTheta);

    if (boid->theta > 3.1415926f) boid->theta -= 3.1415926f * 2;
    else if (boid->theta < -3.1415926f) boid->theta += 3.1415926f * 2;

    MOVE_F(boid->r, maxR, maxDr);
}

void MoveBoidPrecise(
        Boid * boid,
        float targetX,
        float targetY,
        float maxVelocity
        )
{
    float diffX = targetX - boid->x;
    float diffY = targetY - boid->y;

    if (diffX == 0.0f && diffY == 0.0f) return;

    NORMALIZE(diffX, diffY);

    diffX *= maxVelocity;
    diffY *= maxVelocity;

    MOVE_F(boid->dx, diffX, maxVelocity);
    MOVE_F(boid->dy, diffY, maxVelocity);
}

/* unexposed function defs end */
