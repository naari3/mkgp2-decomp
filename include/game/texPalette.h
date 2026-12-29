#ifndef GAME_TEXPALETTE_H
#define GAME_TEXPALETTE_H

/* The game's copy of the Dolphin SDK texture palette loader (texPalette.cpp):
 * the palette file layout, as in the SDK's charPipeline/texPalette.h, and the
 * functions other units call. */

#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>

/* Texture header of a texture palette entry: format stays u32 as in the SDK. */
typedef struct TEXHeader TEXHeader;
struct TEXHeader {
    /* 0x000 */ unsigned short height;
    /* 0x002 */ unsigned short width;
    /* 0x004 */ unsigned int format;
    /* 0x008 */ void *data;
    /* 0x00C */ GXTexWrapMode wrapS;
    /* 0x010 */ GXTexWrapMode wrapT;
    /* 0x014 */ GXTexFilter minFilter;
    /* 0x018 */ GXTexFilter magFilter;
    /* 0x01C */ float lodBias;
    /* 0x020 */ unsigned char edgeLODEnable;
    /* 0x021 */ unsigned char minLOD;
    /* 0x022 */ unsigned char maxLOD;
    /* 0x023 */ unsigned char unpacked;
};

/* Colour table of a texture palette entry. */
typedef struct CLUTHeader CLUTHeader;
struct CLUTHeader {
    /* 0x000 */ unsigned short numEntries;
    /* 0x002 */ unsigned char unpacked;
    /* 0x003 */ unsigned char pad8;
    /* 0x004 */ GXTlutFmt format;
    /* 0x008 */ void *data;
};

/* One palette entry: a texture and its colour table (0 for direct colour). */
typedef struct TEXDescriptor TEXDescriptor;
struct TEXDescriptor {
    /* 0x000 */ TEXHeader *tex;
    /* 0x004 */ CLUTHeader *clut;
};

/* A loaded palette file; the offsets in it are made pointers on load. */
typedef struct TEXPalette TEXPalette;
struct TEXPalette {
    /* 0x000 */ unsigned int versionNumber;
    /* 0x004 */ unsigned int numDescriptors;
    /* 0x008 */ TEXDescriptor *descriptorArray;
};

extern "C" {

void TEXBindPaletteEntry_CI(TEXPalette *pal, GXTexObj *obj, GXTlutObj *tlutObj, unsigned int tlutName, int id);
void TEXBindPaletteEntry_RGB(TEXPalette *pal, GXTexObj *obj, int id);
void TEXReleasePalette(TEXPalette **pal);
TEXDescriptor *TEXGetPaletteEntry(TEXPalette *pal, unsigned int id);
void TEXLoadPalette(TEXPalette **pal, const char *path);
void TEXLoadPalette_Retry(TEXPalette **pal, const char *path);

}

#endif /* GAME_TEXPALETTE_H */
