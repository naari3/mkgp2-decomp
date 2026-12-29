#ifndef GAME_PROFILER_H
#define GAME_PROFILER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void OverlayText_SetColor(unsigned int color);
void OverlayText(int, int, int, const char *, ...);

void DeadCounter_SetIfPositive(int v);
void DeadCounters_PostBootReset(void);
void DebugTextOutput(int channel, const char *fmt, ...);

void Profiler_ResetWriteIndex(void);

}

#endif /* GAME_PROFILER_H */
