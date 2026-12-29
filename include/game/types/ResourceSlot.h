#ifndef GAME_TYPES_RESOURCESLOT_H
#define GAME_TYPES_RESOURCESLOT_H

#include <dolphin/gx/GXStruct.h>
struct TEXPalette;

typedef struct ResourceSlot ResourceSlot;
struct ResourceSlot {
    /* 0x000 */ int id;
    /* 0x004 */ int group;
    /* 0x008 */ struct TEXPalette *palette;
    /* 0x00C */ int count;
    /* 0x010 */ GXTexObj *texObjs;
    /* 0x014 */ GXTlutObj *tlutObjs;
    /* 0x018 */ unsigned char *tlutNames;
    ResourceSlot();
    unsigned char Load(int id);

    void Release();
};

#endif /* GAME_TYPES_RESOURCESLOT_H */
