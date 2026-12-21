#include "enemy_spawner.h"
#include "engine.h"

#include "entities/runner.h"

#include <math.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* function decls */

void PrepareWave(GameState * state, int waveSize);
void EndWave(GameState * state, int waveSize);

char SpawnWaveEnemy(GameState * state, EntityType type);

Vector2 GetSpawnCoords(GameState * state, float dist);

/* function decls end */

EnemySpawner EnemySpawnerInit(Difficulty difficulty)
{
    return (EnemySpawner) {
        .difficulty = difficulty,
        .roundCounter = 0,
        .waveCounter = 0,
        .timeInGame = 0,
        .timeSinceWave = 0,
        .waveSize = 0,
        .enemiesSpawned = 0,
        .wave = NULL,
        .waveDeathStatus = NULL
    };
}

void EnemySpawnerDeinit(EnemySpawner spawner)
{
    free(spawner.wave);
    free(spawner.waveDeathStatus);
}

void EnemySpawnerTick(GameState * state)
{
    if (state->spawner.waveCounter == 0)
    {
        PrepareWave(state, 10);
    }

    while (SpawnWaveEnemy(state, RUNNER_ENTITY));
}

void EnemySpawnerUpdateDeaths(GameState * state)
{
    for (size_t i = 0; i < state->spawner.enemiesSpawned; i++)
    {
        if (state->spawner.waveDeathStatus[i]) continue;

        state->spawner.waveDeathStatus[i] =
            EntityRefToPtr(state->spawner.wave[i])->isDead != 0;
    }
}

/* function defs */

void PrepareWave(GameState * state, int waveSize)
{
    state->spawner.timeSinceWave = 0;
    state->spawner.waveCounter++;

    state->spawner.waveSize = waveSize;
    state->spawner.enemiesSpawned = 0;
    state->spawner.wave = malloc(sizeof(EntityRef) * waveSize);
    state->spawner.waveDeathStatus = malloc(waveSize);
}

void EndWave(GameState * state, int waveSize)
{
    state->spawner.waveSize = 0;
    free(state->spawner.wave);
    free(state->spawner.waveDeathStatus);
    state->spawner.wave = NULL;
    state->spawner.waveDeathStatus = NULL;
}

char SpawnWaveEnemy(GameState * state, EntityType type)
{
    if (state->spawner.waveSize == state->spawner.enemiesSpawned) return 0;

    RunnerInitParams runnerInit = (RunnerInitParams) {
        .health = 10.0f,
        .maxLinearAcc = 0.2f,
        .maxRadialAcc = 0.04f,
        .dims.x = 5.0f,
        .dims.y = 5.0f,
        .maxSpeed = 3.5f
    };

    Entity newEnemy;
    size_t newEnemyIndex;

    switch (type)
    {
        case RUNNER_ENTITY:

            newEnemy = RunnerInit(
                    state->playerRef,
                    runnerInit,
                    GetSpawnCoords(state, 400.0f));

            newEnemyIndex = AddEntity(&state->enemyTeam, newEnemy);

            state->spawner.wave[state->spawner.enemiesSpawned] = EntityRefInit(
                    state, state->enemyTeam.entities + newEnemyIndex);

            state->spawner.enemiesSpawned++;

            return 1;

        default:
            break;
    }

    return 0;
}

Vector2 GetSpawnCoords(GameState * state, float dist)
{
    float theta = (float) ((float)rand()/(float)(RAND_MAX/3.141592f))*2.0f - 3.141592f;

    return (Vector2) {
        .x = cosf(theta) * dist + 250.0f,
        .y = sinf(theta) * dist + 250.0f,
    };
}

/* function defs end */
