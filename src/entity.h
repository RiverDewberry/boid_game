#ifndef ENTITY_H
#define ENTITY_H

#include <raylib.h>
#include <stdlib.h>

#include "global_state.h"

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

typedef struct Hitbox {
    size_t len;
    Rectangle * rects;
} Hitbox;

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

void EntityDeinit(Entity entity);

EntityBuffer EntityBufferInit(size_t initalCapacity, size_t resizeChunkSize);
void EntityBufferDeinit(EntityBuffer buffer);

size_t AddEntity(EntityBuffer * buffer, Entity entity);
void RemoveEntity(EntityBuffer * buffer, size_t index);
void RemoveEntityWithLookup(EntityBuffer * buffer, size_t lookUpIndex);

void EntityDraw(GameState * state, Entity entity);

void EntityMove(GameState * state, Entity * entity, float dt);
void EntityTick(GameState * state, Entity * entity);
void EntityCollide(GameState * state, Entity * one, Entity * two);
void EntityCheckDeath(GameState * state, Entity * entity);

#endif
