#ifndef BOID_SIM_H
#define BOID_SIM_H

#include <stddef.h>

typedef struct Boid {
    float x;
    float y;
    float dx;
    float dy;
} Boid;

typedef struct BoidSim {
    Boid * boids;
    size_t * boidLookup;
    size_t boidCapacity;
    size_t boidCount;
    size_t resizeChunkSize;

    float goalX;
    float goalY;
} BoidSim;

Boid BoidInit(float x, float y);

BoidSim BoidSimInit(size_t initalCapacity, size_t resizeChunkSize);
void BoidSimRun(float dt, float tickSpeed, float * totalTime, BoidSim * sim);
void BoidSimTick(float dt, BoidSim * sim);
void BoidSimDeinit(BoidSim sim);

size_t AddBoid(BoidSim * sim, Boid boid);
void RemoveBoid(BoidSim * sim, size_t lookUpId);
Boid GetBoid(BoidSim sim, size_t lookUpId);
void SetBoid(BoidSim * sim, size_t lookUpId, Boid boid);

#endif
