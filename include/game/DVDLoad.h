#ifndef GAME_DVDLOAD_H
#define GAME_DVDLOAD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct Archive;

#ifdef __cplusplus
extern "C" {
#endif

int DVDLoad_GetFileLength(const char *path);
struct Archive *DVDLoad_OpenAllocReadRelocSync(const char *path);
unsigned char DVDLoad_ReadFileTimed(const char *path, void *buf, long len, long offset, int stage);
void DVDLoad_RecordOpStart(unsigned int offset);
int DVDLoad_WaitIfSamePage(unsigned int offset);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DVDFileInfo.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Called for every TEV stage of a material (stage) and after the last one
 * (done), with the arg given to TevStageHook_Begin. */
typedef void (*TevStageHookFunc)(int result, int arg);
int TevStageHook_Begin(TevStageHookFunc stage, TevStageHookFunc done, int arg);
void TevStageHook_End(void);
float DVDLoad_GetLastReadSec(void);
float DVDLoad_GetMaxReadSec(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DVDLOAD_H */
