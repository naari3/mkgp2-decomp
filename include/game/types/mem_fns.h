#ifndef GAME_TYPES_MEM_FNS_H
#define GAME_TYPES_MEM_FNS_H

/* memset / memcpy / memmove as the game units call them (MSL's <string.h>
 * is not on their include path); the runtime library defines them. The
 * size is size_t (unsigned long under MWCC); the units that wrote
 * `unsigned int` or `u32` get the same code. */
#include "game/types/size_t.h"

#ifdef __cplusplus
extern "C" {
#endif

void *memset(void *dst, int value, size_t n);
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_MEM_FNS_H */
