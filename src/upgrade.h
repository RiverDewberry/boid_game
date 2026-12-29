#ifndef UPGRADE_H
#define UPGRADE_H

#include "engine.h"

typedef enum Upgrade {
    HEALTH_UPGRADE = 0,
    REGEN_UPGRADE = 1,
    BOID_SWARMER_HEALTH_UPGRADE = 2,
    BOID_SWARMER_REGEN_UPGRADE = 3,
    BOID_SWARMER_SPEED_UPGRADE = 4,
    BOID_SWARMER_SIZE_UPGRADE = 5,
    BOID_SWARMER_SPAWN_RATE_UPGRADE = 6,
    BOID_SWARMER_SPAWN_CAP_UPGRADE = 7
} Upgrade;

void GetUpgrades(GameState * state, Upgrade * out, size_t count);
void ApplyUpgrade(GameState * state, Upgrade upgrade);

static const char * UpgradeNames[8] = {
    "Player health",
    "Player regen",
    "Boid health",
    "Boid regen",
    "Boid speed",
    "Boid size",
    "Boid spawn rate",
    "Swarm size"
};

static const char * UpgradeDescriptions[8] = {
    "increase player max health",
    "increase player health regen",
    "increase the health of\nboids in your swarm",
    "increase the regen of\nboids in your swarm",
    "increase the speed of\nboids in your swarm",
    "increase the size of\nboids in your swarm",
    "increase the rate at\nwhich boid spawn",
    "increase the size of\nyour swarm"
};

#endif
