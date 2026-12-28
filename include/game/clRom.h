#ifndef GAME_CLROM_H
#define GAME_CLROM_H

#include "game/types/clRom.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HSD_JObj.h"

extern "C" {

struct clRom;
void *DVDFile_LoadSync(const char *path);
struct clRom *FileLoader_Open(const char *path);
void SetResourceLoadingFlag(unsigned char flag);
int clRom_PurgeAll(void);
void clRom_Release(struct clRom *);
struct HSD_JObj *JObj_GetChild(struct HSD_JObj *self);
void clRom_TakeArchiveData(struct clRom *p);
int Collision_RegisterSpecialFaces(void);
unsigned int clRom_GetPeakCount(void);

}

#endif /* GAME_CLROM_H */
