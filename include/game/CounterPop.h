#ifndef GAME_COUNTERPOP_H
#define GAME_COUNTERPOP_H

#include "game/types/clCounters.h"

/* The HUD displays' pop: a scale that grows to 1.2 and comes back to 1. */

#include <memory>

/* Called each frame after the scale's Step: at 1.2 it starts back to 1,
 * at 1 it stays there. */
static inline void ScaleCounter_ContinuePop(std::auto_ptr<clFloatCounter> &scale)
{
    if (scale->Done()) {
        float value = scale->Value();
        if (1.2f == value) {
            scale->Set(1.2f, 1.0f, 4);
        } else if (1.0f == value) {
            scale->Set(1.0f, 1.0f, 1);
        }
    }
}

#endif
