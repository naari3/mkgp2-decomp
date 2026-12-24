#ifndef GAME_OSALLOC_GAME_H
#define GAME_OSALLOC_GAME_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern void *__OSCurrHeap;
/* The callers pass the heap handle as a pointer; OSAlloc_Game.c takes it as int. */
void *OSAllocFromHeap(void *heap, unsigned long size);
void OSFreeToHeap(void *heap, void *ptr);
void MemoryHeap_GetStats(void *heap, int *total, int *used, int *count);
#ifdef __cplusplus
}
#endif

#endif /* GAME_OSALLOC_GAME_H */
