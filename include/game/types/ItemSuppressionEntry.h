#ifndef GAME_TYPES_ITEMSUPPRESSIONENTRY_H
#define GAME_TYPES_ITEMSUPPRESSIONENTRY_H

#include "game/types/KartCond.h"

struct ItemSuppressionEntry {
    KartCond cond;
    int remainingLaps; /* laps left + 1, -1 for any */
    int minWaypoint;   /* the waypoint index range */
    int maxWaypoint;
};

#endif /* GAME_TYPES_ITEMSUPPRESSIONENTRY_H */
