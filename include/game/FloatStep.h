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

/* Float_StepUp as the smoke pieces write it, with the comparison closed. */
static inline void Float_GrowTo(float *value, float step, float limit)
{
    *value += step;
    if (limit <= *value) *value = limit;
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

/* The same for the kart and its driver, whose code compares the other way. */
static inline void Float_Approach(float &value, float target, float &step)
{
    if (value > target) {
        if ((value -= step) < target) value = target;
    } else {
        if ((value += step) > target) value = target;
    }
}

/* Moves `value` back to 0. */
static inline void Float_ApproachZero(float &value, float step)
{
    if (value < 0.0f) {
        if ((value += step) > 0.0f) value = 0.0f;
    } else if (value > 0.0f) {
        if ((value -= step) < 0.0f) value = 0.0f;
    }
}

#endif /* GAME_FLOATSTEP_H */
