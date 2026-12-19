#ifndef ENEMY_SPAWNER_H
#define ENEMY_SPAWNER_H

#include "engine.h"

EnemySpawner EnemySpawnerInit(Difficulty difficulty);
void EnemySpawnerDeinit(EnemySpawner spawner);

void EnemySpawnerTick(GameState * state);
void EnemySpawnerUpdateDeaths(GameState * state);

#endif
