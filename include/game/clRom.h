#ifndef GAME_CLROM_H
#define GAME_CLROM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct clRom;
void* Archive_GetCurrent(struct clRom *);
void *DVDFile_LoadSync(const char *path);
struct clRom *FileLoader_Open(const char *path);
void SetResourceLoadingFlag(unsigned char flag);
int clRom_PurgeAll(void);
void clRom_Release(struct clRom *);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DObjView.h"
#include "game/types/HSD_JObj.h"

#ifdef __cplusplus
extern "C" {
#endif

struct HSD_JObj *JObj_GetChild(struct HSD_JObj *self);
void clRom_TakeArchiveData(struct clRom *p);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DObjView.h"
#include "game/types/HSD_JObj.h"

#ifdef __cplusplus
extern "C" {
#endif

int Collision_RegisterSpecialFaces(void);
unsigned int clRom_GetPeakCount(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLROM_H */
