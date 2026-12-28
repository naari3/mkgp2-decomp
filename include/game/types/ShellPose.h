#ifndef GAME_TYPES_SHELLPOSE_H
#define GAME_TYPES_SHELLPOSE_H

#include "game/types/Vec.h"

/* A held shell's pose (g_shellPoses, ItemObject_Tick.cpp, two per
 * variant): animation, sound effect, scale, offset and rotation. The
 * second pose of a pair is the offset the held shell grows from. */
typedef struct ShellPose ShellPose;
struct ShellPose {
    /* 0x000 */ int anim;
    /* 0x004 */ int se;
    /* 0x008 */ float scale;
    /* 0x00C */ Vec pos;
    /* 0x018 */ Vec rot;
};

#endif /* GAME_TYPES_SHELLPOSE_H */
