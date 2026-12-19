#include "enemy_spawner.h"
#include "engine.h"

#include <stddef.h>
#include <stdlib.h>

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
    
}

void EnemySpawnerUpdateDeaths(GameState * state)
{
    for (size_t i = 0; i < state->spawner.enemiesSpawned; i++)
    {
        state->spawner.waveDeathStatus[i] =
            EntityRefToPtr(state->spawner.wave[i])->isDead != 0;
    }
}
