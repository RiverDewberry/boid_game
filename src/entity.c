#include "entity.h"

#include <raylib.h>

/* unexposed function defs */

char CheckHitboxCollision(Hitbox one, Hitbox two);
char EntityCheckInteraction(Entity one, Entity two);

/* unexposed function defs end */

Entity EntityInit(EntityType type);
void EntityDeinit(Entity entity);

char CheckHitboxCollision(Hitbox one, Hitbox two);
char EntityCheckInteraction(Entity one, Entity two);

EntityBuffer EntityBufferInit(size_t initalCapacity, size_t resizeChunkSize);
Void BoidSimDeinit(BoidSim sim);

size_t AddEntity(EntityBuffer buffer, Entity entity);
void RemoveEntity(EntityBuffer buffer, Entity * entity);

void EntityMove(Entity * entity, float dt);
void EntityTick(Entity * entity);
void EntityCollide(Entity * one, Entity * two);
void EntityCheckDeath(Entity * entity);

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

