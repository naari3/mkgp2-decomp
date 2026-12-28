#ifndef GAME_COLLISION_FILE_LOAD_PRIVATE_H
#define GAME_COLLISION_FILE_LOAD_PRIVATE_H
/* The SDK's DVDFileInfo (game/types/DVDFileInfo.h: dolphin/dvd.h needs a
 * C library include profile the game units are built without). */
#include "game/types/DVDFileInfo.h"
extern int DVDOpen(const char *, DVDFileInfo *);
extern int DVDReadPrio(DVDFileInfo *, void *, int, int, int);
extern int DVDClose(DVDFileInfo *);
#endif
