#include "game/ProfilerMetrics.h"

void Profiler_RecordFrame(int slot, float value) {
    if (MetricSlot_IsOutOfRange(slot) == 1) {
        return;
    }
    g_metricsTable[slot].value += value;
}
