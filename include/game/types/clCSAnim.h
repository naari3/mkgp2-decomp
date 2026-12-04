#ifndef GAME_TYPES_CLCSANIM_H
#define GAME_TYPES_CLCSANIM_H
/* One node of a result-screen sprite animation (csAnim.cpp: game/csAnim.c,
 * 0x70 bytes): a keyframe track and the sprite it moves; the nodes of a
 * part are chained through next (CSAnim_Append). C++ only. */
#include "game/types/ResCtrl.h"

struct CSAnimKey;

struct clCSAnim {
    int id;
    clCSAnim *next;
    int flags;
    int frame;
    int index;
    CSAnimKey *keys;
    ResCtrl res; /* 0x18: the sprite this node animates */
    clCSAnim(int res, int a, int b, const void *params, int c);
    ~clCSAnim();
};

#endif /* GAME_TYPES_CLCSANIM_H */
