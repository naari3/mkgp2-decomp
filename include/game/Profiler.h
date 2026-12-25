#ifndef GAME_PROFILER_H
#define GAME_PROFILER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void OverlayText_SetColor(unsigned int v);
void OverlayText(int, int, int, const char *, ...);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void DeadCounter_SetIfPositive(int v);
void DeadCounters_PostBootReset(void);
void DebugTextOutput(int channel, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void Profiler_ResetWriteIndex(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PROFILER_H */
