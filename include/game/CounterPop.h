#ifndef GAME_COUNTERPOP_H
#define GAME_COUNTERPOP_H

#include "game/clGame.h"
#include "game/types/clCounters.h"

/* The HUD displays' pop: a scale that grows to 1.2 and comes back to 1. */

#include <memory>

/* Starts the pop. */
static inline void ScaleCounter_StartPop(std::auto_ptr<clFloatCounter> &scale)
{
    scale->Set(1.0f, 1.2f, 4);
}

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

/* One frame of the pop. */
static inline void ScaleCounter_StepPop(std::auto_ptr<clFloatCounter> &scale)
{
    scale->Step();
    ScaleCounter_ContinuePop(scale);
}

/* A part that has slid in pops once the countdown is down to 2. */
static inline void HudPart_PopAtCountdown(int &state, int pop, std::auto_ptr<clFloatCounter> &scale)
{
    if (g_countdownPhase <= 2) {
        ScaleCounter_StartPop(scale);
        state = pop;
    }
}

/* Counts down the frames until a HUD part slides out; at the end it starts
 * the slide to offset. */
static inline void HudPart_CountHideDelay(int &delay, int &state, int slideOut,
                                          std::auto_ptr<clFloatCounter> &slide, float offset) {
    if (delay > 0) {
        delay--;
        if (delay <= 0) {
            delay = 0;
            state = slideOut;
            slide->Set(0.0f, offset, 7);
        }
    }
}

#endif
