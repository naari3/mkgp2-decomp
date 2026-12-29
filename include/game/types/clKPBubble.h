#ifndef GAME_TYPES_CLKPBUBBLE_H
#define GAME_TYPES_CLKPBUBBLE_H

#include "game/types/Vec.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct HSD_DObj;
struct clNormal3D;
struct clLavaSplash;

/* One fireball: it leaps from points[1] to points[2], as high as points[0],
 * in 120 frames, then waits (delay) and leaps again. */
struct FireballSlot {
    Vec points[3]; Vec pos; float rx, ry, rz, t; int delay;  /* rz is never changed from 0 */
    unsigned char visible; char pad[3];
    struct Drop { Vec pos; float scale; } drops[10]; /* the trail of fire drops, shrinking */
    int cooldown, randIdx;
};

/* The fireballs that leap out of the lava on the Bowser castle course
 * (clKPBubble.cpp). */
struct clKPBubble : clMapEffectParts {
    virtual ~clKPBubble();
    virtual void Update();
    virtual void Draw();
    clLavaSplash *splash; /* the course's lava splashes, set by the factory */
    clNormal3D *sphere, *fireBubble, *drop;
    HSD_DObj *nodes;   /* the flame frames of bubble_fire.dat */
    int selected;      /* the frame shown, cycling through 15 */
    FireballSlot *slots;
    int count;
    clKPBubble(HSD_JObj *root);
};
#endif /* GAME_TYPES_CLKPBUBBLE_H */
