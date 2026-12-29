#ifndef GAME_TYPES_HITCOOLDOWNENTRY_H
#define GAME_TYPES_HITCOOLDOWNENTRY_H

#include "game/types/KartCond.h"

struct HitCooldownEntry {
    KartCond cond;
    int cooldown;
};

#endif /* GAME_TYPES_HITCOOLDOWNENTRY_H */
