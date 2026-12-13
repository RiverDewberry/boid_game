#include "player.h"

#include <raylib.h>

Entity PlayerInit(void);
void PlayerDeinit(Entity * entity);

void PlayerDraw(GameState * state, Entity player);

void PlayerMove(GameState * state, Entity * player, float dt);
void PlayerTick(GameState * state, Entity * player);
void PlayerCollide(GameState * state, Entity * player, Entity * other);
void PlayerCheckDeath(GameState * state, Entity * player);
