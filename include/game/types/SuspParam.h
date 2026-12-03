#ifndef GAME_TYPES_SUSPPARAM_H
#define GAME_TYPES_SUSPPARAM_H

/* Suspension tuning, one entry per axle (front, rear): g_suspParams[2],
 * indexed by wheel >> 1. */
typedef struct SuspParam {
    float limit;   /* maximum compression */
    float target;  /* rest value CarObject starts each wheel at */
    float rateUp;
    float rateDown;
    unsigned char pad10[8];
} SuspParam;

#endif /* GAME_TYPES_SUSPPARAM_H */
