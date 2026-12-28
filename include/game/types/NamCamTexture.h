#ifndef GAME_TYPES_NAMCAMTEXTURE_H
#define GAME_TYPES_NAMCAMTEXTURE_H

#include "game/types/SavedGXState.h"

/* The camera texture keeps the GX state it changes, to put it back after
 * (NamCamTexture_ctor saves it, NamCamTexture_Restore puts it back). */
typedef struct NamCamTexture NamCamTexture;
extern "C" void NamCamTexture_ctor(void *self);
struct NamCamTexture {
    unsigned char saved;
    SavedGXState gx;
    NamCamTexture() { NamCamTexture_ctor(this); }
    ~NamCamTexture() {}
};

#endif /* GAME_TYPES_NAMCAMTEXTURE_H */
