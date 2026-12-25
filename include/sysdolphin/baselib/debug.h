#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_DEBUG_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_DEBUG_H

/* Functions of baselib/debug.c that the game calls. */

#ifdef __cplusplus
extern "C" {
#endif

void __assert(const char *file, int line, const char *cond);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_DEBUG_H */
