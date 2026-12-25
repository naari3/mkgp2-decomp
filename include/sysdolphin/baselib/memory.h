#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_MEMORY_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_MEMORY_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void HSD_Free(void *p);
void *HSD_MemAlloc(unsigned long size);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_MEMORY_H */
