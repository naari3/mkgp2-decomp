#ifndef GAME_CLROM_H
#define GAME_CLROM_H

#include "game/types/clRom.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct clRom;
void *DVDFile_LoadSync(const char *path);
struct clRom *FileLoader_Open(const char *path);
void SetResourceLoadingFlag(unsigned char flag);
int clRom_PurgeAll();
int Collision_RegisterSpecialFaces();
unsigned int clRom_GetPeakCount();

}

#endif /* GAME_CLROM_H */
