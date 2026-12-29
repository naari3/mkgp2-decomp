#ifndef GAME_OSALLOC_GAME_H
#define GAME_OSALLOC_GAME_H

#ifdef __cplusplus
extern "C" {
#endif
/* The current heap handle (OSHeapHandle, an int; -1 while there is none). */
extern volatile int __OSCurrHeap;
void *OSAllocFromHeap(int heap, unsigned long size);
void OSFreeToHeap(int heap, void *ptr);
void MemoryHeap_GetStats(int heap, long *total, long *largest, long *count);

void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps);
unsigned int TEXPalette_GetTotalLoadedSize(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_OSALLOC_GAME_H */
