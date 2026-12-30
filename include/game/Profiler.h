#ifndef GAME_PROFILER_H
#define GAME_PROFILER_H

void OverlayText_SetColor(unsigned int color);
extern "C" void OverlayText(int, int, int, const char *, ...);

void DeadCounter_SetIfPositive(int v);
void DeadCounters_PostBootReset(void);
extern "C" void DebugTextOutput(int channel, const char *fmt, ...);

void Profiler_ResetWriteIndex(void);

#endif /* GAME_PROFILER_H */
