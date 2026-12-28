#ifndef GAME_TYPES_DBGPARTICLE_H
#define GAME_TYPES_DBGPARTICLE_H

/* One of the debug menu's 500 animated sprites (g_dbgParticles).
 * 0x100 bytes. The constructor is defined in DbgMenu.cpp; the array and
 * its static initializer are DbgScene_InitAnimSlotArray.cpp's. */
#include "game/types/AnimState.h"

struct AnimEntry;
struct Particle {
    float x;
    float y;
    int id;
    int type;
    unsigned char done;
    unsigned char pad11[3];
    AnimState anim;
    int handle;
    Particle();
    void ResetParticle(AnimEntry *anim);
};

#endif /* GAME_TYPES_DBGPARTICLE_H */
