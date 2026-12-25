#ifndef GAME_OSALLOC_GAME_H
#define GAME_OSALLOC_GAME_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
/* The current heap handle (OSHeapHandle, an int; -1 while there is none). */
extern volatile int __OSCurrHeap;
void *OSAllocFromHeap(int heap, unsigned long size);
void OSFreeToHeap(int heap, void *ptr);
void MemoryHeap_GetStats(int heap, long *total, long *largest, long *count);
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps);
unsigned int TEXPalette_GetTotalLoadedSize(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_OSALLOC_GAME_H */
