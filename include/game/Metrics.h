#ifndef GAME_METRICS_H
#define GAME_METRICS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

float MetricsTable_Get(int index);
float Profiler_DrawBar(int x, int y, int index);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void MetricsTable_ResetAll(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_METRICS_H */
