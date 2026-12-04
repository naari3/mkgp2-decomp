#ifndef GAME_TYPES_NAMCAMTEXTURE_H
#define GAME_TYPES_NAMCAMTEXTURE_H

#include "game/types/SavedGXState.h"

/* The camera texture keeps the GX state it changes, to put it back after
 * (NamCamTexture_ctor saves it, NamCamTexture_Restore puts it back). */
typedef struct NamCamTexture NamCamTexture;
#ifdef __cplusplus
extern "C" void NamCamTexture_ctor(void *self);
#endif
struct NamCamTexture {
    unsigned char saved;
    SavedGXState gx;
#ifdef __cplusplus
    NamCamTexture() { NamCamTexture_ctor(this); }
    ~NamCamTexture() {}
#endif
};

#endif /* GAME_TYPES_NAMCAMTEXTURE_H */
