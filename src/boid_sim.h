#ifndef BOID_SIM_H
#define BOID_SIM_H

#include <stddef.h>

typedef struct Boid {
    float x; // x position
    float y; // y position
    float dx; // change in x
    float dy; // change in y
    float theta; // angle currently facing
    float oldTheta; // angle previously facing
    float r; // speed in direction of theta
    
    float maxSpeed;
    float maxLinearAcc;
    float maxRadialAcc;
} Boid;

typedef struct BoidSim {
    Boid * boids;
    size_t * boidLookup;
    size_t * boidLookupInverse;
    size_t boidCapacity;
    size_t boidCount;
    size_t resizeChunkSize;

    float goalX;
    float goalY;
} BoidSim;

Boid BoidInit(float x, float y, float maxSpeed, float linearAcc, float radAcc);

BoidSim BoidSimInit(size_t initalCapacity, size_t resizeChunkSize);
void BoidSimMove(BoidSim * sim, float dt);
void BoidSimMoveAtIndex(BoidSim * sim, size_t index, float dt);
void BoidSimTick(BoidSim * sim);
void BoidSimDeinit(BoidSim sim);

size_t AddBoid(BoidSim * sim, Boid boid);
void RemoveBoid(BoidSim * sim, size_t index);
void RemoveBoidWithLookup(BoidSim * sim, size_t lookUpIndex);

#endif
