#ifndef GAME_CLTPLLOAD_H
#define GAME_CLTPLLOAD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void OverlayView_Setup(unsigned int mode);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void G2DSprite_GetWrapSize(float *, float *);

}

#include "game/texPalette.h"

/*
 * clTPLexp (RTTI): a counted handle on a loaded TPL palette. clTPLLoad: the
 * same plus one texture descriptor per palette entry (game/clTPLLoad.cpp).
 * 0x14 bytes.
 */
/* GXTexObj/GXTlutObj: the SDK's when the unit has them (G2DLoad.cpp), else
 * the same-sized stand-ins (clTPLLoad.cpp builds without include/libc). */
#ifndef _DOLPHIN_GX_GXSTRUCT_H_
#include <dolphin/gx/GXStruct.h>
#endif

/* One palette entry bound for drawing (TEXBindPaletteEntry_CI/_RGB), with
 * its size and half-texel UV bounds. 0x44 bytes; G2DLoad.cpp draws them. */
struct TPLTexture {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    unsigned short x, y, width, height;
    float u0, v0, u1, v1;
};

class clTPLexp {
public:
    /* the destructor is declared first so that the vtable pointer is at 0 */
    virtual ~clTPLexp();
    TEXPalette *palette;
    int refs;
    int count; /* set before clTPLLoad's vtable pointer is stored, so it is the base's */
    clTPLexp(const char *name) : palette(0), refs(1) {
        TEXLoadPalette_Retry(&palette, name);
        count = palette->numDescriptors;
    }
};
class clTPLLoad : public clTPLexp {
public:
    TPLTexture *textures; /* one bound texture per palette entry */
    clTPLLoad(const char *name);
    virtual ~clTPLLoad();
    TPLTexture *GetTextures() const { return textures; }
};

#endif /* GAME_CLTPLLOAD_H */
