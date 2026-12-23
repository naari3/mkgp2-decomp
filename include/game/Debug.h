#ifndef GAME_DEBUG_H
#define GAME_DEBUG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void DebugPrintf(const char *fmt, ...);
void OSPanic(const char *file, int line, const char *msg, ...);
void OSReport(const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DEBUG_H */
