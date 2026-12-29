#ifndef PLAYER_ENTITY_H
#define PLAYER_ENTITY_H

#include <raylib.h>

#include "../engine.h"
#include "../weapons.h"

typedef struct PlayerData {
    Rectangle area;
    Vector2 velocity;

    Hitbox hbox;

    float health;
    float maxHealth;
    float regen;

    Weapon weapon;
} PlayerData;

Entity PlayerInit(GameState * state);
void PlayerDeinit(Entity entity);

void PlayerDraw(GameState * state, Entity player);

void PlayerMove(GameState * state, Entity * player, float dt);
void PlayerTick(GameState * state, Entity * player);
void PlayerCollide(GameState * state, Entity * player, Entity * other);
void PlayerCheckDeath(GameState * state, Entity * player);

void CreatePlayerInGame(GameState * state);

#endif
