#ifndef ENTITY_EFFECTS_H
#define ENTITY_EFFECTS_H

#include "engine.h"

char CanDamageEntity(Entity * source, Entity * target);
float DamageEntity(Entity * source, Entity * target, float amount);

#endif
