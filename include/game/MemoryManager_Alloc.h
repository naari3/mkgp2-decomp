#ifndef GAME_MEMORYMANAGER_ALLOC_H
#define GAME_MEMORYMANAGER_ALLOC_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *Alloc(unsigned long size);
void *AllocArray(unsigned long);
void *MemoryManager_AllocTagged(unsigned long size, const char *file, int line);
void MemoryManager_Free(void *);
void MemoryManager_TimedFree(void *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MEMORYMANAGER_ALLOC_H */
