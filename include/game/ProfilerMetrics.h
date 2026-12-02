#ifndef GAME_PROFILERMETRICS_H
#define GAME_PROFILERMETRICS_H

#include "game/types/MetricSlot.h"

static inline unsigned char MetricSlot_IsOutOfRange(int index)
{
    if (index < 0 || index >= METRIC_SLOT_COUNT) {
        return 1;
    }
    return 0;
}

#endif /* GAME_PROFILERMETRICS_H */
