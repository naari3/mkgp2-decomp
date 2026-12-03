#pragma cplusplus on
#pragma push
#pragma exceptions off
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
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

extern char *const Profiler_DrawBar_rodata_802E9B7C[METRIC_SLOT_COUNT];
extern const char lbl_802E9C3C[];
extern void OverlayText(int, int x, int y, const char *fmt, ...);

float Profiler_DrawBar(int x, int y, int index) {
    float ratio;
    float value;

    if (MetricSlot_IsOutOfRange(index) == 1) {
        return 0.0f;
    }
    ratio = 0.0f;
    value = g_metricsTable[index].value;
    if (value > ratio) {
        ratio = value / 0.016666668f;
    }
    OverlayText(1, x, y + 3, lbl_802E9C3C, Profiler_DrawBar_rodata_802E9B7C[index], ratio);
    return ratio;
}

#pragma push
#pragma exceptions off

void Profiler_RecordFrame(int slot, float value) {
    if (MetricSlot_IsOutOfRange(slot) == 1) {
        return;
    }
    g_metricsTable[slot].value += value;
}
#pragma pop

#pragma push
#pragma exceptions off
#pragma cplusplus on
#pragma exceptions on

#include "game/types/MetricSlot.h"

extern "C" {
MetricSlot g_metricsTable[METRIC_SLOT_COUNT];
}
#pragma pop
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

