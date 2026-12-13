#ifndef PLAYER_ENTITY_H
#define PLAYER_ENTITY_H

#include "../entity.h"

typedef struct PlayerData {
    
} PlayerData;

Entity PlayerInit(void);
void PlayerDeinit(Entity * entity);

void PlayerDraw(GameState * state, Entity player);

void PlayerMove(GameState * state, Entity * player, float dt);
void PlayerTick(GameState * state, Entity * player);
void PlayerCollide(GameState * state, Entity * player, Entity * other);
void PlayerCheckDeath(GameState * state, Entity * player);

#endif
