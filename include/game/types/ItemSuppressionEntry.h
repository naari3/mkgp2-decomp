#ifndef GAME_TYPES_ITEMSUPPRESSIONENTRY_H
#define GAME_TYPES_ITEMSUPPRESSIONENTRY_H

#include "game/types/KartCond.h"

struct ItemSuppressionEntry {
    KartCond cond;
    int item;
    int minValue;
    int maxValue;
};

#endif /* GAME_TYPES_ITEMSUPPRESSIONENTRY_H */
