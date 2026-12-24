#ifndef GAME_DVDLOAD_H
#define GAME_DVDLOAD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct Archive;

#ifdef __cplusplus
extern "C" {
#endif

unsigned long DVDLoad_GetFileLength(const char *);
struct Archive *DVDLoad_OpenAllocReadRelocSync(const char *path);
void DVDLoad_ReadFileTimed(const char *, void *, unsigned long, int, int);
void DVDLoad_RecordOpStart(unsigned long);
void DVDLoad_WaitIfSamePage(unsigned long);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DVDLOAD_H */
