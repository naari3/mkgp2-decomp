#ifndef GAME_TYPES_HANDHELDPOSE_H
#define GAME_TYPES_HANDHELDPOSE_H

#include "game/types/Vec.h"

/* How a handheld item sits (g_handheldItemPoses, ItemObject_Tick.cpp): on
 * the kart or in the hand, its scale, offset and rotation. */
typedef struct HandheldPose HandheldPose;
struct HandheldPose {
    /* 0x000 */ signed char onKart;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ float scale;
    /* 0x008 */ Vec ofs;
    /* 0x014 */ Vec rot;
};

#endif /* GAME_TYPES_HANDHELDPOSE_H */
