#ifndef GAME_TYPES_VEC_H
#define GAME_TYPES_VEC_H

/* <dolphin/mtx.h> defines the same struct under the same VEC_DEFINED guard,
 * so a unit can include both. */
#ifndef VEC_DEFINED
#define VEC_DEFINED
typedef struct Vec {
    float x;
    float y;
    float z;
} Vec;
#endif

#endif /* GAME_TYPES_VEC_H */
