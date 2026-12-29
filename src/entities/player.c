#include "player.h"
#include "../engine.h"
#include "../keybind.h"
#include "../weapons.h"

#include <math.h>
#include <raylib.h>

Entity PlayerInit(GameState * state)
{
    PlayerData * player = malloc(sizeof(PlayerData));

    player->area = (Rectangle) {
        .x = 240.0f,
        .y = 240.0f,
        .width = 20.0f,
        .height = 20.0f
    };

    player->velocity.x = 0.0f;
    player->velocity.y = 0.0f;

    player->hbox.len = 1;
    player->hbox.rects = &player->area;

    player->health = 25.0f;
    player->maxHealth = 25.0f;
    player->regen = 0.001f;

    player->weapon = WeaponInit(state, BOID_SWARM);

    return (Entity) {
        .hitbox = &player->hbox,
        .team = PLAYER_TEAM,
        .data = player,
        .isDead = 0,
        .type = PLAYER_ENTITY
    };
}

void PlayerDeinit(Entity entity)
{
    WeaponDeinit(((PlayerData *)entity.data)->weapon);

    free(entity.data);
}

void PlayerDraw(GameState * state, Entity player)
{
    PlayerData * p = (PlayerData *) player.data;
    DrawRectangleRec(p->area, DARKBLUE);

    Rectangle velocityIndicator;
    velocityIndicator.x = p->area.x + 5.0f + p->velocity.x/* * (IsKeyDown(state->shootKey.key) ? 0.5f : 1.0f) */;
    velocityIndicator.y = p->area.y + 5.0f + p->velocity.y/* * (IsKeyDown(state->shootKey.key) ? 0.5f : 1.0f) */;
    velocityIndicator.height = 10.0f;
    velocityIndicator.width = 10.0f;

    float speed = sqrtf(p->velocity.x*p->velocity.x+p->velocity.y*p->velocity.y);

    //DrawRectangleRec(velocityIndicator, /*IsKeyDown(state->shootKey.key) ? LIGHTGRAY : */SKYBLUE);
    DrawRectangleRec(velocityIndicator, (speed > 2.0f) ? LIGHTGRAY : SKYBLUE);

    WeaponDraw(state, p->weapon);
}

void PlayerMove(GameState * state, Entity * player, float dt)
{
    PlayerData * p = (PlayerData *) player->data;
    p->area.x += p->velocity.x * dt;
    p->area.y += p->velocity.y * dt;

    if (p->area.x < 0.0f) p->area.x = 0.0f;
    if (p->area.y < 0.0f) p->area.y = 0.0f;
    if (p->area.x + p->area.width > 500.0f) p->area.x = 500.0f - p->area.width;
    if (p->area.y + p->area.height > 500.0f) p->area.y = 500.0f - p->area.height;

    WeaponMove(state, p->weapon, dt);
}

void PlayerTick(GameState * state, Entity * player)
{
    PlayerData * p = (PlayerData *) player->data;

    p->health += p->regen;
    if (p->health > p->maxHealth) p->health = p->maxHealth;

    float speed = sqrtf(
            p->velocity.x * p->velocity.x +
            p->velocity.y * p->velocity.y
            );

    if (speed != 0.0f)
    {
        p->velocity.x /= speed;
        p->velocity.y /= speed;

        speed *= 0.8f;

        p->velocity.x *= speed;
        p->velocity.y *= speed;
    }

    char upKey = KeybindGet(&state->upKey);
    char downKey = KeybindGet(&state->downKey);
    char leftKey = KeybindGet(&state->leftKey);
    char rightKey = KeybindGet(&state->rightKey);

    Vector2 acc = (Vector2) {.x = 0.0f, .y = 0.0f};

    if (IS_DOWN(upKey)) acc.y -= 1.0f;
    if (IS_DOWN(downKey)) acc.y += 1.0f;
    if (IS_DOWN(leftKey)) acc.x -= 1.0f;
    if (IS_DOWN(rightKey)) acc.x += 1.0f;

    float accQuantity = sqrtf(acc.x * acc.x + acc.y * acc.y);

    if (accQuantity != 0.0f)
    {
        acc.x /= accQuantity;
        acc.y /= accQuantity;

        p->velocity.x += acc.x;
        p->velocity.y += acc.y;
    }

    WeaponTick(state, p->weapon);
}

void PlayerCollide(GameState * state, Entity * player, Entity * other)
{
    return;
}

void PlayerCheckDeath(GameState * state, Entity * player)
{
    PlayerData * p = (PlayerData *) player->data;

    if (p->health <= 0.0f) KillEntity(player, 1);

    return;
}

void CreatePlayerInGame(GameState * state)
{
    Entity player = PlayerInit(state);
    size_t playerIndex = AddEntity(&state->playerTeam, player);
    state->playerRef = EntityRefInit(state, state->playerTeam.entities + playerIndex);
}
