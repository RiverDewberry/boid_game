#include "upgrade.h"

#include "entities/player.h"
#include "weapons.h"
#include "weapons/boid_swarmer.h"

void GetUpgrades(GameState *state, Upgrade *out, size_t count)
{
    float upgradeOdds[8];

    upgradeOdds[HEALTH_UPGRADE] = 1.0f;
    upgradeOdds[REGEN_UPGRADE] = 0.25f;
    upgradeOdds[BOID_SWARMER_HEALTH_UPGRADE] = 0.2f;
    upgradeOdds[BOID_SWARMER_REGEN_UPGRADE] = 0.1f;
    upgradeOdds[BOID_SWARMER_SPEED_UPGRADE] = 0.01f;
    upgradeOdds[BOID_SWARMER_SIZE_UPGRADE] = 0.01f;
    upgradeOdds[BOID_SWARMER_SPAWN_RATE_UPGRADE] = 0.02f;
    upgradeOdds[BOID_SWARMER_SPAWN_CAP_UPGRADE] = 0.2f;

    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;
    BoidSwarmer * b = (BoidSwarmer *) p->weapon.data;

    if (b->spawnRate < 20) upgradeOdds[BOID_SWARMER_SPAWN_RATE_UPGRADE] = 0.0f;

    for (size_t i = 0; i < count; i++)
    {
        float sum = 0.0f;

        for (size_t j = 0; j < 8; j++)
        {
            sum += upgradeOdds[j];
        }

        float random = (float) ((float)rand()/(float)((float)RAND_MAX/sum));

        for (size_t j = 0; j < 8; j++)
        {
            random -= upgradeOdds[j];

            if (random <= 0.0f)
            {
                out[i] = j;
                upgradeOdds[j] = 0.0f;
                break;
            }
        }
    }
}

void ApplyUpgrade(GameState *state, Upgrade upgrade)
{
    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;
    BoidSwarmer * b = (BoidSwarmer *) p->weapon.data;

    switch (upgrade)
    {
        case HEALTH_UPGRADE:
            p->maxHealth += 10.0f;
            p->health += 10.0f;
            break;

        case REGEN_UPGRADE:
            p->regen += 0.002f;
            break;

        case BOID_SWARMER_HEALTH_UPGRADE:
            b->damage += 0.25f;
            break;

        case BOID_SWARMER_REGEN_UPGRADE:
            b->regen += 0.5f;
            break;

        case BOID_SWARMER_SPEED_UPGRADE:
            b->speed += 0.05f;
            break;

        case BOID_SWARMER_SIZE_UPGRADE:
            b->size += 0.1f;
            break;

        case BOID_SWARMER_SPAWN_RATE_UPGRADE:
            b->spawnRate -= 10;
            if (b->spawnRate < 20) b->spawnRate = 20;
            break;

        case BOID_SWARMER_SPAWN_CAP_UPGRADE:
            b->maxBoids += 5;
            break;
    }
}
