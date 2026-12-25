#ifndef GAME_DVDLOAD_H
#define GAME_DVDLOAD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct Archive;

#ifdef __cplusplus
extern "C" {
#endif

#ifndef DVDLOAD_OWNER /* the callers' view; DVDLoad.c defines it as `int DVDLoad_GetFileLength(const char *path)` */
int DVDLoad_GetFileLength(const char *path);
#endif
struct Archive *DVDLoad_OpenAllocReadRelocSync(const char *path);
#ifndef DVDLOAD_OWNER /* the callers' view; DVDLoad.c defines it as `unsigned char DVDLoad_ReadFileTimed(const char *path, void *buf, long len, long offset, int stage)` */
unsigned char DVDLoad_ReadFileTimed(const char *path, void *buf, long len, long offset, int stage);
#endif
#ifndef DVDLOAD_OWNER /* the callers' view; DVDLoad.c defines it as `void DVDLoad_RecordOpStart(unsigned int offset)` */
void DVDLoad_RecordOpStart(unsigned int offset);
#endif
#ifndef DVDLOAD_OWNER /* the callers' view; DVDLoad.c defines it as `int DVDLoad_WaitIfSamePage(unsigned int offset)` */
int DVDLoad_WaitIfSamePage(unsigned int offset);
#endif

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DVDFileInfo.h"

#ifdef __cplusplus
extern "C" {
#endif

void DVDLoad_AsyncStop(void);
float DVDLoad_GetLastReadSec(void);
float DVDLoad_GetMaxReadSec(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DVDLOAD_H */
