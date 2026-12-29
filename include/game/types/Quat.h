#ifndef GAME_TYPES_QUAT_H
#define GAME_TYPES_QUAT_H

/* <dolphin/mtx.h> defines the same struct (its Quaternion) under the same
 * QUAT_DEFINED guard, so a unit can include both. */
#ifndef QUAT_DEFINED
#define QUAT_DEFINED
typedef struct Quat {
    float x;
    float y;
    float z;
    float w;
} Quat;
#endif

#endif /* GAME_TYPES_QUAT_H */
