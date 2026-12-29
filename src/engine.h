#ifndef ENGINE_H
#define ENGINE_H

#include <raylib.h>
#include <stdlib.h>

#include "keybind.h"

typedef enum Team {
    PLAYER_TEAM,
    ENEMY_TEAM
} Team;

typedef enum EntityType {
    // A player
    PLAYER_ENTITY,

    // A basic entity that just runs towards a target entity and crashes into
    // it, dealing damage to both itself and the target
    RUNNER_ENTITY,

    // An entity in a boid sim, behaves much like a runner
    BOID_ENTITY,

    // An entity that holds a boid swarm
    BOID_SWARM_ENTITY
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

// A reference to an entity in a buffer that is stable
typedef struct EntityRef {
    EntityBuffer * bufPtr;
    size_t index;
} EntityRef;

typedef enum Difficulty {
    EASY_DIFFICULTY = 0,
    NORMAL_DIFFFICULTY = 1,
    HARD_DIFFFICULTY = 2,
} Difficulty;

typedef struct EnemySpawner {
   
    Difficulty difficulty;

    int roundCounter;

    int waveCounter;
    int timeSinceWave;

    size_t waveSize;
    size_t enemiesSpawned;
    size_t enemiesAlive;
    EntityRef * wave;
    char * waveDeathStatus;

    float spawnOdds[4];
} EnemySpawner;

typedef enum GameScreen {
    MAIN_MENU,
    KEYBINDS_MENU,
    IN_GAME,
    IN_GAME_PAUSED,
    DEATH_SCREEN,
    UPGRADE_SCREEN
} GameScreen;

typedef struct GameState {
    int targetFps;
    int targetTps;
    float timeCounter;

    GameScreen screen;
    Camera2D cam;

    Keybind upKey;
    Keybind downKey;
    Keybind leftKey;
    Keybind rightKey;

    Keybind shootKey;

    Keybind pauseKey;

    Difficulty selectedDifficulty;

    EnemySpawner spawner;
    
    EntityRef playerRef;

    EntityBuffer playerTeam;
    EntityBuffer enemyTeam;
} GameState;

GameState GameStateInit();
void GameStateDeinit(GameState * gameState);

void TickGameState(GameState * gameState);
// NOTE: dt must be <= 1.0f
void UpdateGameState(GameState * gameState, float * timeCounter, float dt);
void DrawGameState(GameState * gameState);
void PollGameStateInputs(GameState * gameState);
void ResetGameStatePolls(GameState * gameState);

void EntityDeinit(Entity entity);

EntityBuffer EntityBufferInit(size_t initalCapacity, size_t resizeChunkSize);
void EntityBufferDeinit(EntityBuffer buffer);

size_t AddEntity(EntityBuffer * buffer, Entity entity);
void KillEntity(Entity * entity, char atCheckDeath);
void RemoveEntity(EntityBuffer * buffer, size_t index);
void RemoveEntityWithLookup(EntityBuffer * buffer, size_t lookUpIndex);

EntityRef EntityRefInit(GameState * state, Entity * entity);
Entity * EntityRefToPtr(EntityRef ref);

void EntityDraw(GameState * state, Entity entity);

void EntityMove(GameState * state, Entity * entity, float dt);
void EntityTick(GameState * state, Entity * entity);
void EntityCollide(GameState * state, Entity * one, Entity * two);
void EntityHandlePostCollision(GameState * state, Entity * entity);

void EntityCheckDeath(GameState * state, Entity * entity);

#endif
