#ifndef GAME_TYPES_CLKPBUBBLE_H
#define GAME_TYPES_CLKPBUBBLE_H

#include "game/types/Vec.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct HSD_DObj;
struct clNormal3D;
struct clLavaSplash;

typedef Vec BoxVec;
struct BoxSlot {
    BoxVec points[3]; BoxVec pos; float rx, ry, rz, t; int delay;  /* rz is never changed from 0 */
    unsigned char visible; char pad[3];
    struct Shadow { BoxVec pos; float scale; } shadows[10];
    int cooldown, randIdx;
};
/* The KP course's lava bubbles (clKPBubble.cpp). */
struct clKPBubble : clMapEffectParts {
    virtual ~clKPBubble();
    virtual void Update();
    virtual void Draw();
    clLavaSplash *splash; /* the course's lava splashes, set by the factory */
    clNormal3D *sphere, *fireBubble, *drop;
    HSD_DObj *nodes;
    int selected;
    BoxSlot *slots;
    int count;
    clKPBubble(HSD_JObj *root);
};
#endif /* GAME_TYPES_CLKPBUBBLE_H */
