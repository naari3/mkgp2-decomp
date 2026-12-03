#ifndef GAME_TYPES_DVDFILEINFO_H
#define GAME_TYPES_DVDFILEINFO_H

/* The SDK's DVDFileInfo (dolphin/dvd.h) for game files that do not pull in
 * the SDK headers. The command block stays opaque. */
typedef struct DVDFileInfo {
    /* 0x00 */ unsigned char cb[0x30];
    /* 0x30 */ unsigned int startAddr;
    /* 0x34 */ unsigned int length;
    /* 0x38 */ void *callback;
} DVDFileInfo;

#endif /* GAME_TYPES_DVDFILEINFO_H */
