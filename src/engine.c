#include "engine.h"

#include "./entities/player.h"
#include "./entities/runner.h"
#include "./entities/boid.h"
#include "./entities/boidSim.h"

#include "enemy_spawner.h"

#include "keybind.h"
#include "game_screens.h"

#include <raylib.h>
#include <err.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

/* Macros */

#define LOOP_OVER_ENTITY_BUFFER_ALIVE(buffer) \
    for (\
            size_t i = 0, index = buffer.entityLookup[0]; \
            i < buffer.entityCount;\
            i++, index = buffer.entityLookup[i]) \
            if (buffer.entities[index].isDead != 0) continue; else

#define LOOP_OVER_ENTITY_BUFFER_ALL(buffer) \
    for (\
            size_t i = 0, index = buffer.entityLookup[0]; \
            i < buffer.entityCount;\
            i++, index = buffer.entityLookup[i])

/* Macros end */

/* unexposed function defs */

void HandleDeadEntities(EntityBuffer * buffer);

void HandleCollisions(GameState * state, EntityBuffer * buffers, size_t bufferNum);

char CheckHitboxCollision(Hitbox one, Hitbox two);
char EntityCheckInteraction(Entity one, Entity two);

/* unexposed function defs end */

GameState GameStateInit()
{
    GameState retval;

    retval.upKey = KeybindInit(KEY_W);
    retval.downKey = KeybindInit(KEY_S);
    retval.leftKey = KeybindInit(KEY_A);
    retval.rightKey = KeybindInit(KEY_D);
    retval.shootKey = KeybindInit(KEY_SPACE);
    retval.pauseKey = KeybindInit(KEY_P);

    retval.screen = MAIN_MENU;

    retval.targetFps = 60;
    retval.targetTps = 30;
    retval.timeCounter = 0.0f;

    retval.selectedDifficulty = NORMAL_DIFFFICULTY;

    return retval;
}

void GameStateDeinit(GameState * gameState)
{
    SetGameScreen(gameState, MAIN_MENU);
}

void TickGameState(GameState * gameState)
{
    PollGameStateInputs(gameState);

    EnemySpawnerTick(gameState);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityTick(gameState, gameState->playerTeam.entities + index);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityTick(gameState, gameState->enemyTeam.entities + index);

    ResetGameStatePolls(gameState);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityMove(gameState, gameState->playerTeam.entities + index, 1.0f);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityMove(gameState, gameState->enemyTeam.entities + index, 1.0f);

    EntityBuffer buffers[2] = {gameState->playerTeam, gameState->enemyTeam};

    HandleCollisions(gameState, buffers, 2);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityHandlePostCollision(gameState, gameState->playerTeam.entities + index);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityHandlePostCollision(gameState, gameState->enemyTeam.entities + index);

    HandleDeadEntities(&gameState->playerTeam);
    HandleDeadEntities(&gameState->enemyTeam);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityCheckDeath(gameState, gameState->playerTeam.entities + index);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityCheckDeath(gameState, gameState->enemyTeam.entities + index);

    EnemySpawnerUpdateDeaths(gameState);
}

void UpdateGameState(GameState * gameState, float * timeCounter, float dt)
{
    if (*timeCounter == 0.0f && dt == 1.0f)
    {
        TickGameState(gameState);
        return;
    }

    PollGameStateInputs(gameState);

    if (*timeCounter == 0.0f)
    {
        EnemySpawnerTick(gameState);

        LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
            EntityTick(gameState, gameState->playerTeam.entities + index);

        LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
            EntityTick(gameState, gameState->enemyTeam.entities + index);

        ResetGameStatePolls(gameState);

        LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
            EntityMove(gameState, gameState->playerTeam.entities + index, dt);

        LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
            EntityMove(gameState, gameState->enemyTeam.entities + index, dt);

        *timeCounter += dt;
        return;
    }

    float timeUntilNewTick = 1.0f - *timeCounter;
    
    if (dt < timeUntilNewTick)
    {
        LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
            EntityMove(gameState, gameState->playerTeam.entities + index, dt);

        LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
            EntityMove(gameState, gameState->enemyTeam.entities + index, dt);

        *timeCounter += dt;
        return;
    }

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityMove(gameState, gameState->playerTeam.entities + index, timeUntilNewTick);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityMove(gameState, gameState->enemyTeam.entities + index, timeUntilNewTick);

    EntityBuffer buffers[2] = {gameState->playerTeam, gameState->enemyTeam};

    HandleCollisions(gameState, buffers, 2);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityHandlePostCollision(gameState, gameState->playerTeam.entities + index);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityHandlePostCollision(gameState, gameState->enemyTeam.entities + index);

    HandleDeadEntities(&gameState->playerTeam);
    HandleDeadEntities(&gameState->enemyTeam);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityCheckDeath(gameState, gameState->playerTeam.entities + index);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityCheckDeath(gameState, gameState->enemyTeam.entities + index);

    EnemySpawnerUpdateDeaths(gameState);

    dt -= timeUntilNewTick;
    *timeCounter = dt;

    if (dt == 0.0f) return;

    EnemySpawnerTick(gameState);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityTick(gameState, gameState->playerTeam.entities + index);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityTick(gameState, gameState->enemyTeam.entities + index);

    ResetGameStatePolls(gameState);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityMove(gameState, gameState->playerTeam.entities + index, dt);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityMove(gameState, gameState->enemyTeam.entities + index, dt);
}

void DrawGameState(GameState * gameState)
{
    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->enemyTeam)
        EntityDraw(gameState, gameState->enemyTeam.entities[index]);

    LOOP_OVER_ENTITY_BUFFER_ALIVE(gameState->playerTeam)
        EntityDraw(gameState, gameState->playerTeam.entities[index]);
}

void PollGameStateInputs(GameState * gameState)
{
    KeybindPoll(&gameState->upKey);
    KeybindPoll(&gameState->downKey);
    KeybindPoll(&gameState->leftKey);
    KeybindPoll(&gameState->rightKey);
    KeybindPoll(&gameState->shootKey);
    KeybindPoll(&gameState->pauseKey);
}

void ResetGameStatePolls(GameState * gameState)
{
    KeybindReset(&gameState->upKey);
    KeybindReset(&gameState->downKey);
    KeybindReset(&gameState->leftKey);
    KeybindReset(&gameState->rightKey);
    KeybindReset(&gameState->shootKey);
    KeybindReset(&gameState->pauseKey);
}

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
    buffer->entityLookupInverse[entityId] = buffer->entityCount;
    buffer->entityCount++;
    return entityId;
}

void KillEntity(Entity * entity, char atCheckDeath)
{
    entity->isDead = 1 + (atCheckDeath != 0);
}

void RemoveEntity(EntityBuffer * buffer, size_t index)
{
    RemoveEntityWithLookup(buffer, buffer->entityLookupInverse[index]);
}

void RemoveEntityWithLookup(EntityBuffer * buffer, size_t lookUpIndex)
{
    EntityDeinit(buffer->entities[buffer->entityLookup[lookUpIndex]]);

    buffer->entityCount--;

    if (lookUpIndex == buffer->entityCount) return;

    buffer->entityLookupInverse[buffer->entityLookup[buffer->entityCount]] = lookUpIndex;

    buffer->entityLookup[lookUpIndex] ^= buffer->entityLookup[buffer->entityCount];
    buffer->entityLookup[buffer->entityCount] ^= buffer->entityLookup[lookUpIndex];
    buffer->entityLookup[lookUpIndex] ^= buffer->entityLookup[buffer->entityCount];
}

EntityRef EntityRefInit(GameState * state, Entity * entity)
{
    EntityRef retval;

    switch (entity->team)
    {
        case PLAYER_TEAM:
            retval =  (EntityRef) {
                .bufPtr = &state->playerTeam,
                .index = (size_t) (((size_t) entity) - ((size_t) state->playerTeam.entities)) / sizeof(Entity)
            };
            break;

        case ENEMY_TEAM:
            retval = (EntityRef) {
                .bufPtr = &state->enemyTeam,
                .index = (size_t) (((size_t) entity) - ((size_t) state->enemyTeam.entities)) / sizeof(Entity)
            };
            break;

        default:
            err(EXIT_FAILURE, "Entity referenced that was not on a team\n");
    }
    

    return retval;
}

Entity * EntityRefToPtr(EntityRef ref)
{
    return ref.bufPtr->entities + ref.index;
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

        case BOID_ENTITY:
            BoidEntityDraw(state, entity);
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

        case BOID_ENTITY:
            BoidEntityMove(state, entity, dt);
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

        case BOID_ENTITY:
            BoidEntityTick(state, entity);
            break;

        case BOID_SWARM_ENTITY:
            BoidSwarmEntityTick(state, entity);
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

        case BOID_ENTITY:
            BoidEntityCollide(state, one, two);
            break;

        default:
            break;
    }
}

void EntityHandlePostCollision(GameState * state, Entity * entity)
{
    switch (entity->type) {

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

        case BOID_ENTITY:
            BoidEntityCheckDeath(state, entity);
            break;

        case BOID_SWARM_ENTITY:
            BoidSwarmEntityCheckDeath(state, entity);
            break;

        default:
            break;
    }
}

/* unexposed function implementations */

void HandleDeadEntities(EntityBuffer * buffer)
{
    // cursed macro bs
    LOOP_OVER_ENTITY_BUFFER_ALL((*buffer))
    {
        if (buffer->entities[index].isDead == 2)
        {
           RemoveEntity(buffer, index);
           i--;
        } else if (buffer->entities[index].isDead == 1)
        {
            buffer->entities[index].isDead = 2;
        }
    }
}

void HandleCollisions(GameState * state, EntityBuffer * buffers, size_t bufferNum)
{
    for (size_t i = 0; i < bufferNum; i++)
    {
        for (size_t j = 0; j < bufferNum; j++)
        {

            if (i == j)
            {

                for (
                        size_t k = 0, index = buffers[i].entityLookup[0];
                        k < buffers[i].entityCount;
                        k++, index = buffers[i].entityLookup[k]
                    )
                {

                    Entity * one = buffers[i].entities + index;

                    if (one->isDead != 0) continue;

                    for (
                            size_t l = 0, jndex = buffers[j].entityLookup[0];
                            l < buffers[j].entityCount;
                            l++, jndex = buffers[j].entityLookup[l]
                        )
                    {
                        if (k == l) continue;

                        Entity * two = buffers[j].entities + jndex;

                        if (two->isDead != 0) continue;

                        char oneInteractsWithTwo = EntityCheckInteraction(*one, *two);
                        char twoInteractsWithOne = EntityCheckInteraction(*two, *one);

                        if (oneInteractsWithTwo || twoInteractsWithOne)
                        {
                            if (CheckHitboxCollision(*(one->hitbox), *(two->hitbox)))
                            {
                                if (oneInteractsWithTwo)
                                {
                                    EntityCollide(state, one, two);
                                }

                                if (twoInteractsWithOne)
                                {
                                    EntityCollide(state, two, one);
                                }

                            }
                        }
                    }
                }

            } else {

                for (
                        size_t k = 0, index = buffers[i].entityLookup[0];
                        k < buffers[i].entityCount;
                        k++, index = buffers[i].entityLookup[k]
                    )
                {

                    Entity * one = buffers[i].entities + index;

                    if (one->isDead != 0) continue;

                    for (
                            size_t l = 0, jndex = buffers[j].entityLookup[0];
                            l < buffers[j].entityCount;
                            l++, jndex = buffers[j].entityLookup[l]
                        )
                    {
                        Entity * two = buffers[j].entities + jndex;

                        if (two->isDead != 0) continue;

                        char oneInteractsWithTwo = EntityCheckInteraction(*one, *two);
                        char twoInteractsWithOne = EntityCheckInteraction(*two, *one);

                        if (oneInteractsWithTwo || twoInteractsWithOne)
                        {
                            if (CheckHitboxCollision(*one->hitbox, *two->hitbox))
                            {
                                if (oneInteractsWithTwo)
                                {
                                    EntityCollide(state, one, two);
                                }

                                if (twoInteractsWithOne)
                                {
                                    EntityCollide(state, two, one);
                                }

                            }
                        }
                    }
                }
            }

        }
    }
}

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

                case BOID_ENTITY:
                    return areEnemies;

                default:
                    break;
            }

            break;

        case BOID_ENTITY:

            switch (two.type)
            {
                case PLAYER_ENTITY:
                    return areEnemies;

                case RUNNER_ENTITY:
                    return areEnemies;

                case BOID_ENTITY:
                    return areEnemies;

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
