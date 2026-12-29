#ifndef GAME_FLOATSTEP_H
#define GAME_FLOATSTEP_H

/* One frame of a value that moves towards a limit and stops there. In
 * their own header so that only their users carry the inlines. */

static inline void Float_StepUp(float *value, float step, float limit)
{
    *value += step;
    if (limit < *value) *value = limit;
}

static inline void Float_StepDown(float *value, float step, float limit)
{
    *value -= step;
    if (*value < limit) *value = limit;
}

/* Moves *value by `step` towards `target` and stops there. */
static inline void Float_StepTo(float *value, float target, float step)
{
    if (*value < target) {
        Float_StepUp(value, step, target);
    } else {
        Float_StepDown(value, step, target);
    }
}

#endif /* GAME_FLOATSTEP_H */
