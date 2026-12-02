#include "game/ProfilerMetrics.h"

extern "C" {
extern const float lbl_806D247C;

void MetricsTable_ResetAll(void) {
    for (int i = 0; i < METRIC_SLOT_COUNT; i++) {
        g_metricsTable[i].value = lbl_806D2478;
    }
}

float MetricsTable_Get(int index) {
    if (MetricSlot_IsOutOfRange(index) == 1) {
        return lbl_806D2478;
    }
    float value = g_metricsTable[index].value;
    float result = lbl_806D2478;
    if (value > result) {
        result = value / lbl_806D247C;
    }
    return result;
}
}
