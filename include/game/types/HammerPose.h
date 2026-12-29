#ifndef GAME_TYPES_HAMMERPOSE_H
#define GAME_TYPES_HAMMERPOSE_H

#include "game/types/Vec.h"

/* A held hammer's pose (g_hammerPoses, Item_Tick_Hammer, two per
 * variant): model, sound effect, scale, offset and rotation. The second
 * pose of a pair is the offset the hammer grows from. */
typedef struct HammerPose HammerPose;
struct HammerPose {
    /* 0x000 */ int modelIndex;  /* ITEMMODEL_* */
    /* 0x004 */ int se;          /* SE_*, when it hits a kart */
    /* 0x008 */ float scale;
    /* 0x00C */ Vec pos;
    /* 0x018 */ Vec rot;
};

#endif /* GAME_TYPES_HAMMERPOSE_H */
