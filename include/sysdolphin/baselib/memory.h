#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_MEMORY_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_MEMORY_H

#ifdef __cplusplus
extern "C" {
#endif

void HSD_Free(void *ptr);
void *HSD_MemAlloc(unsigned long size);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_MEMORY_H */
