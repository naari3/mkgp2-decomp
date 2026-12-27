#ifndef GAME_TYPES_TEXHEADER_H
#define GAME_TYPES_TEXHEADER_H

#include <dolphin/gx/GXEnum.h>

/* Texture header of a texture palette entry (the Dolphin SDK's TEXHeader,
 * charPipeline/texPalette.h): format stays u32 there too. */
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

#endif /* GAME_TYPES_TEXHEADER_H */
