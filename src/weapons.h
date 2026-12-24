#ifndef WEAPON_H
#define WEAPON_H

#include "engine.h"

typedef enum WeaponType {
    BOID_SWARM
} WeaponType;

typedef struct Weapon {
    WeaponType type;
    void * data;
} Weapon;

Weapon WeaponInit(GameState * state, WeaponType type);
void WeaponDeinit(Weapon weapon);

void WeaponDraw(GameState * state, Weapon weapon);
void WeaponTick(GameState * state, Weapon weapon);
void WeaponMove(GameState * state, Weapon weapon, float dt);

#endif
