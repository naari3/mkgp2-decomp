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

/* As in sysdolphin: an expression. The compiler gives __FILE__ without its
 * folder, so the strings come out as in the target. */
#define HSD_ASSERT(line, cond) ((cond) ? ((void)0) : __assert(__FILE__, line, #cond))

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_DEBUG_H */
