#ifndef GAME_TYPES_SMOKEVEC_H
#define GAME_TYPES_SMOKEVEC_H

/* Three floats initialised as one aggregate (DrawEffectSmokeFx.cpp's
 * angle and tilt tables). */
typedef struct SmokeVec SmokeVec;
struct SmokeVec {
    /* 0x000 */ float v[3];
};

#endif /* GAME_TYPES_SMOKEVEC_H */
