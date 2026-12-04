#include "boid_sim.h"

#include <err.h>
#include <stddef.h>
#include <stdlib.h>

/* unexposed functions */

void TickBoid(BoidSim * sim, size_t index);

/* unexposed functions end */

Boid BoidInit(float x, float y)
{
    return (Boid) {.x = 0.0f, .y = 0.0f, .dx = 0.0f, .dy = 0.0f};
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
            newBoidLookup[i] = i + sim->boidCapacity;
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
    sim->boids[index].dx = 5.0f;
    sim->boids[index].dy = 5.0f;
}

/* unexposed function defs end */
