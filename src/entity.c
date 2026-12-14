#include "entity.h"

#include "entities/player.h"
#include "entities/runner.h"

#include "global_state.h"

#include <raylib.h>
#include <err.h>

/* unexposed function defs */

char CheckHitboxCollision(Hitbox one, Hitbox two);
char EntityCheckInteraction(Entity one, Entity two);

/* unexposed function defs end */

void EntityDeinit(Entity entity)
{
    switch (entity.type)
    {
        case PLAYER_ENTITY:
            PlayerDeinit(entity);
            break;

        case RUNNER_ENTITY:
            RunnerDeinit(entity);
            break;

        default:
            break;
    }
}

EntityBuffer EntityBufferInit(size_t initalCapacity, size_t resizeChunkSize)
{
    EntityBuffer retval;
    retval.entities = malloc(sizeof(Entity) * initalCapacity);
    retval.entityLookup = malloc(sizeof(size_t) * initalCapacity);
    retval.entityLookupInverse = malloc(sizeof(size_t) * initalCapacity);

    if (
            retval.entities == NULL ||
            retval.entityLookup == NULL ||
            retval.entityLookupInverse == NULL
       ) err(
           EXIT_FAILURE,
           "EntityBuffer failed to init with .entityCapacity = %lu\n",
           initalCapacity
           );

    for (size_t i = 0; i < initalCapacity; i++) retval.entityLookup[i] = i;
    for (size_t i = 0; i < initalCapacity; i++) retval.entityLookupInverse[i] = i;

    retval.entityCapacity = initalCapacity;
    retval.entityCount = 0;
    retval.resizeChunkSize = resizeChunkSize;

    return retval;
}

void EntityBufferDeinit(EntityBuffer buffer)
{
    for (
            size_t i = 0, index = buffer.entityLookup[0];
            i < buffer.entityCount;
            i++, index = buffer.entityLookup[i]
        )
    {
        EntityDeinit(buffer.entities[index]);
    }

    free(buffer.entityLookup);
    free(buffer.entityLookupInverse);
    free(buffer.entities);
}

size_t AddEntity(EntityBuffer * buffer, Entity entity)
{
    if (buffer->entityCapacity <= buffer->entityCount)
    {
        size_t newCapacity = buffer->entityCapacity + buffer->resizeChunkSize;
        Entity * newEntities = malloc(sizeof(entity) * newCapacity);
        size_t * newEntityLookup = malloc(sizeof(size_t) * newCapacity);
        size_t * newEntityLookupInverse = malloc(sizeof(size_t) * newCapacity);

        if (
                newEntities == NULL ||
                newEntityLookup == NULL ||
                newEntityLookupInverse == NULL
           ) err(
               EXIT_FAILURE,
               "EntityBuffer failed to resize to .entityCapacity = %lu\n",
               newCapacity
               );

        for (size_t i = 0; i < buffer->entityCapacity; i++)
        {
            newEntities[i] = buffer->entities[i];
            newEntityLookup[i] = buffer->entityLookup[i];
            newEntityLookupInverse[i] = buffer->entityLookupInverse[i];
        }

        for (size_t i = 0; i < buffer->resizeChunkSize; i++)
        {
            newEntityLookup[i + buffer->entityCapacity] = i + buffer->entityCapacity;
            newEntityLookupInverse[i + buffer->entityCapacity] = i + buffer->entityCapacity;
        }

        free(buffer->entities);
        free(buffer->entityLookup);
        free(buffer->entityLookupInverse);

        buffer->entities = newEntities;
        buffer->entityLookup = newEntityLookup;
        buffer->entityLookupInverse = newEntityLookupInverse;
        buffer->entityCapacity = newCapacity;
    }

    size_t entityId = buffer->entityLookup[buffer->entityCount];
    buffer->entities[entityId] = entity;
    buffer->entityCount++;
    return entityId;
}

void RemoveEntity(EntityBuffer * buffer, size_t index)
{
    RemoveEntityWithLookup(buffer, buffer->entityLookupInverse[index]);
}

void RemoveEntityWithLookup(EntityBuffer * buffer, size_t lookUpIndex)
{
    buffer->entityCount--;

    buffer->entityLookup[lookUpIndex] ^= buffer->entityLookup[buffer->entityCount];
    buffer->entityLookup[buffer->entityCount] ^= buffer->entityLookup[lookUpIndex];
    buffer->entityLookup[lookUpIndex] ^= buffer->entityLookup[buffer->entityCount];

    buffer->entityLookupInverse[buffer->entityLookup[lookUpIndex]] = lookUpIndex;
}

void EntityDraw(GameState * state, Entity entity)
{
    switch (entity.type) {
        case PLAYER_ENTITY:
            PlayerDraw(state, entity);
            break;

        case RUNNER_ENTITY:
            RunnerDraw(state, entity);
            break;

        default:
            break;
    }
}

void EntityMove(GameState * state, Entity * entity, float dt)
{
    switch (entity->type) {
        case PLAYER_ENTITY:
            PlayerMove(state, entity, dt);
            break;

        case RUNNER_ENTITY:
            RunnerMove(state, entity, dt);
            break;

        default:
            break;
    }
}

void EntityTick(GameState * state, Entity * entity)
{
    switch (entity->type) {
        case PLAYER_ENTITY:
            PlayerTick(state, entity);
            break;

        case RUNNER_ENTITY:
            RunnerTick(state, entity);
            break;

        default:
            break;
    }
}

void EntityCollide(GameState * state, Entity * one, Entity * two)
{
    switch (one->type) {
        case PLAYER_ENTITY:
            PlayerCollide(state, one, two);
            break;

        case RUNNER_ENTITY:
            RunnerCollide(state, one, two);
            break;

        default:
            break;
    }
}

void EntityCheckDeath(GameState * state, Entity * entity)
{
    switch (entity->type) {
        case PLAYER_ENTITY:
            PlayerCheckDeath(state, entity);
            break;

        case RUNNER_ENTITY:
            RunnerCheckDeath(state, entity);
            break;

        default:
            break;
    }
}

/* unexposed function implementations */

char CheckHitboxCollision(Hitbox one, Hitbox two)
{

    for (size_t i = 0; i < one.len; i++)
    {
        for (size_t j = 0; j < two.len; j++)
        {
            if (CheckCollisionRecs(one.rects[i], two.rects[j]))
                return 1;
        }
    }

    return 0;
}

char EntityCheckInteraction(Entity one, Entity two)
{
    char areEnemies = one.team != two.team;

    switch (one.type)
    {
        case PLAYER_ENTITY:

            break;

        case RUNNER_ENTITY:

            switch (two.type)
            {
                case PLAYER_ENTITY:
                    return areEnemies;

                case RUNNER_ENTITY:
                    return 1;

                default:
                    break;
            }

            break;

        default:
            break;
    }

    return 0;
}

/* unexposed function implementations end */

