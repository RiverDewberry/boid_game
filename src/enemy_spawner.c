#include "enemy_spawner.h"
#include "engine.h"

#include "entities/runner.h"

#include <math.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* internal types */

typedef enum EnemyType {
    BASIC_RUNNER,
    MINI_RUNNER_SWARM,
    RUNNER_ASSASSIN,
    RUNNER_ORBITER
} EnemyType;

/* internal types end */

/* function decls */

void PrepareWave(GameState * state, int waveSize);
void EndWave(GameState * state, int waveSize);

char SpawnWaveEnemy(GameState * state, EnemyType type);

void SpawnRunner(GameState * state, RunnerInitParams initParams, float dist);

void SpawnBasicRunner(GameState * state);
void SpawnMiniRunnerSwarm(GameState * state);
void SpawnRunnerAssassin(GameState * state);
void SpawnRunnerOrbiter(GameState * state);

Vector2 GetSpawnCoords(GameState * state, float dist, float * theta);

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
        PrepareWave(state, 15);
    }

    SpawnWaveEnemy(state, MINI_RUNNER_SWARM);
    SpawnWaveEnemy(state, MINI_RUNNER_SWARM);
    SpawnWaveEnemy(state, RUNNER_ORBITER);
    SpawnWaveEnemy(state, RUNNER_ORBITER);
    SpawnWaveEnemy(state, RUNNER_ORBITER);
    SpawnWaveEnemy(state, RUNNER_ASSASSIN);
    SpawnWaveEnemy(state, RUNNER_ASSASSIN);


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

char SpawnWaveEnemy(GameState * state, EnemyType type)
{
    if (state->spawner.waveSize == state->spawner.enemiesSpawned) return 0;

    switch (type)
    {
        case BASIC_RUNNER:
            SpawnBasicRunner(state);
            break;

        case MINI_RUNNER_SWARM:
            SpawnMiniRunnerSwarm(state);
            break;

        case RUNNER_ASSASSIN:
            SpawnRunnerAssassin(state);
            break;

        case RUNNER_ORBITER:
            SpawnRunnerOrbiter(state);
            break;

        default:
            return 0;
    }

    return 1;
}

void SpawnRunner(GameState * state, RunnerInitParams initParams, float dist)
{
    if (state->spawner.waveSize == state->spawner.enemiesSpawned) return;

    float theta;

    Entity newEnemy = RunnerInit(
            state->playerRef,
            initParams,
            GetSpawnCoords(state, dist, &theta));

    theta += 3.1415926f;
    if (theta > 3.1415926f) theta -= 3.1415926f * 2.0f;

    ((RunnerData *) newEnemy.data)->theta = theta;

    size_t newEnemyIndex = AddEntity(&state->enemyTeam, newEnemy);

    state->spawner.wave[state->spawner.enemiesSpawned] = EntityRefInit(
            state, state->enemyTeam.entities + newEnemyIndex);

    state->spawner.enemiesSpawned++;
}

void SpawnBasicRunner(GameState * state)
{
    RunnerInitParams runnerInit = (RunnerInitParams) {
        .health = 2.0f,
            .maxLinearAcc = 0.2f,
            .maxRadialAcc = 0.04f,
            .dims.x = 7.0f,
            .dims.y = 7.0f,
            .maxSpeed = 1.5f
    };

    SpawnRunner(state, runnerInit, 350.0f);
}

void SpawnMiniRunnerSwarm(GameState * state)
{
    RunnerInitParams runnerInit = (RunnerInitParams) {
        .health = 1.5f,
            .maxLinearAcc = 0.15f,
            .maxRadialAcc = 0.03f,
            .dims.x = 4.0f,
            .dims.y = 4.0f,
            .maxSpeed = 1.0f
    };

    for (int i = 0; i < 5; i++)
    {
        SpawnRunner(state, runnerInit, 350.0f + 50.0f * i);
    }
}

void SpawnRunnerAssassin(GameState * state)
{
    RunnerInitParams runnerInit = (RunnerInitParams) {
        .health = 25.0f,
            .maxLinearAcc = 0.05f,
            .maxRadialAcc = 0.05f,
            .dims.x = 10.0f,
            .dims.y = 10.0f,
            .maxSpeed = 2.5f
    };

    SpawnRunner(state, runnerInit, 350.0f);
}

void SpawnRunnerOrbiter(GameState * state)
{
    RunnerInitParams runnerInit = (RunnerInitParams) {
        .health = 1.0f,
            .maxLinearAcc = 1.0f,
            .maxRadialAcc = 0.001f,
            .dims.x = 6.0f,
            .dims.y = 6.0f,
            .maxSpeed = 3.5f
    };

    SpawnRunner(state, runnerInit, 750.0f);
}

Vector2 GetSpawnCoords(GameState * state, float dist, float * theta)
{
    *theta = (float) ((float)rand()/(float)(RAND_MAX/3.141592f))*2.0f - 3.141592f;

    return (Vector2) {
        .x = cosf(*theta) * dist + 250.0f,
        .y = sinf(*theta) * dist + 250.0f
    };
}

/* function defs end */
