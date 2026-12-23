#ifndef GAME_TYPES_CLTPLLOAD_H
#define GAME_TYPES_CLTPLLOAD_H

/*
 * clTPLexp (RTTI): a counted handle on a loaded TPL palette. clTPLLoad: the
 * same plus one texture descriptor per palette entry (game/clTPLLoad.cpp).
 * 0x14 bytes.
 */
/* GXTexObj/GXTlutObj: the SDK's when the unit has them (G2DLoad.cpp), else
 * the same-sized stand-ins (clTPLLoad.cpp builds without include/libc). */
#ifndef _DOLPHIN_GX_GXSTRUCT_H_
#include "game/types/GXTexObj.h"
#include "game/types/GXTlutObj.h"
#endif

struct PaletteView { int unused; int count; };
/* One palette entry bound for drawing (TEXBindPaletteEntry_CI/_RGB), with
 * its size and half-texel UV bounds. 0x44 bytes; G2DLoad.cpp draws them. */
struct TPLTexture {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    unsigned short x, y, width, height;
    float u0, v0, u1, v1;
};
extern "C" void TEXLoadPalette_Retry(PaletteView **, const char *);

class clTPLexp {
public:
    /* the destructor is declared first so that the vtable pointer is at 0 */
    virtual ~clTPLexp();
    PaletteView *palette;
    int refs;
    int count; /* set before clTPLLoad's vtable pointer is stored, so it is the base's */
    clTPLexp(const char *name) : palette(0), refs(1) {
        TEXLoadPalette_Retry(&palette, name);
        count = palette->count;
    }
};
class clTPLLoad : public clTPLexp {
public:
    TPLTexture *data;
    clTPLLoad(const char *name);
    virtual ~clTPLLoad();
};

#endif /* GAME_TYPES_CLTPLLOAD_H */
