#ifndef GAME_TYPES_CLTPLLOAD_H
#define GAME_TYPES_CLTPLLOAD_H

/*
 * clTPLexp (RTTI): a counted handle on a loaded TPL palette. clTPLLoad: the
 * same plus one texture descriptor per palette entry (game/clTPLLoad.cpp).
 * 0x14 bytes.
 */
struct PaletteView { int unused; int count; };
struct PaletteTextureView;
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
    PaletteTextureView *data;
    clTPLLoad(const char *name);
    virtual ~clTPLLoad();
};

#endif /* GAME_TYPES_CLTPLLOAD_H */
