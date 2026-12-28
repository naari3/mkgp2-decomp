#ifndef GAME_METRICS_H
#define GAME_METRICS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

float MetricsTable_Get(int index);
float Profiler_DrawBar(int x, int y, int index);

void MetricsTable_ResetAll(void);

}

#endif /* GAME_METRICS_H */
