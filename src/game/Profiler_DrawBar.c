#include "game/ProfilerMetrics.h"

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
