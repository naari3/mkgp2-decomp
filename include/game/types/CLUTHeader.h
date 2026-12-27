#ifndef GAME_TYPES_CLUTHEADER_H
#define GAME_TYPES_CLUTHEADER_H

#include <dolphin/gx/GXEnum.h>

/* Colour table of a texture palette entry (the Dolphin SDK's CLUTHeader). */
typedef struct CLUTHeader CLUTHeader;
struct CLUTHeader {
    /* 0x000 */ unsigned short numEntries;
    /* 0x002 */ unsigned char unpacked;
    /* 0x003 */ unsigned char pad8;
    /* 0x004 */ GXTlutFmt format;
    /* 0x008 */ void *data;
};

#endif /* GAME_TYPES_CLUTHEADER_H */
