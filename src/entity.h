#ifndef ENTITY_H
#define ENTITY_H

#include <raylib.h>

typedef enum Team {
    PLAYER_TEAM,
    ENEMY_TEAM
} Team;

typedef enum EntityType {
    // A player
    PLAYER_ENTITY,

    // A basic entity that just runs towards a target entity and crashes into
    // it, dealing damage to both itself and the target
    RUNNER_ENTITY
} EntityType;

typedef struct Entity {
    EntityType type;
    Hitbox * hitbox;
    void * data;
    Team team;

    char isDead; // the entity is dead when != 0
} Entity;

typedef struct EntityBuffer {
    Entity * entities;
    size_t * entityLookup;
    size_t * entityLookupInverse;
    size_t entityCapacity;
    size_t entityCount;
    size_t resizeChunkSize;
} EntityBuffer;

typedef struct Hitbox {
    size_t len;
    Rectangle * rects;
} Hitbox;

Entity EntityInit(EntityType type);
void EntityDeinit(Entity entity);

EntityBuffer EntityBufferInit(size_t initalCapacity, size_t resizeChunkSize);
Void BoidSimDeinit(BoidSim sim);

size_t AddEntity(EntityBuffer buffer, Entity entity);
void RemoveEntity(EntityBuffer buffer, Entity * entity);

void EntityMove(Entity * entity, float dt);
void EntityTick(Entity * entity);
void EntityCollide(Entity * one, Entity * two);
void EntityCheckDeath(Entity * entity);

#endif
