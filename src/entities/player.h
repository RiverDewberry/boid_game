#ifndef PLAYER_ENTITY_H
#define PLAYER_ENTITY_H

#include <raylib.h>

#include "../engine.h"

typedef struct PlayerData {
    Rectangle area;
    Vector2 velocity;

    Hitbox hbox;

    float health;
} PlayerData;

Entity PlayerInit(void);
void PlayerDeinit(Entity entity);

void PlayerDraw(GameState * state, Entity player);

void PlayerMove(GameState * state, Entity * player, float dt);
void PlayerTick(GameState * state, Entity * player);
void PlayerCollide(GameState * state, Entity * player, Entity * other);
void PlayerCheckDeath(GameState * state, Entity * player);

void PlayerAddToGamestate(GameState * state, Entity * player);

#endif
