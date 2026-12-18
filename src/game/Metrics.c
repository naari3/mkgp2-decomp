#pragma cplusplus on
#include "game/ProfilerMetrics.h"

/* Slot names, in slot order, for the on-screen list. */
static const char *const s_metricNames[METRIC_SLOT_COUNT] = {
    "SYSTEM  ", "RENDER  ", "DRAW    ", "MAP     ",
    "MODEL   ", "EFFECT  ", "NOWJOB  ", "MIYOSHI ",
    "YAMANA  ", "HIDAKA  ", "YOKOME  ", "MIYAZAKI",
    "FONT    ", "SPRITE  ", "ITEM    ", "ANIM    ",
    "GRCHK   ", "LOAD    ", "SHADOW  ", "ALLOC   ",
    "DRAWMAN ", "BACKUPBUFFER", "KART-EXEC", "KART-DRAW",
    "KART-MOTION", "EFFECT-EXEC", "EFFECT-DRAW", "EFFECT-MOTION",
    "ITEM-EXEC", "ITEM-DRAW", "ITEM-MOTION", "MAP-EXEC",
    "MAP-DRAW", "MAP-EFFECT", "MAP-OBJ-EXEC", "MAP-OBJ-DRAW",
    "ITEMBOX", "COIN", "NETWORK", "ENEMY",
    "PLAYER", "DRAWMAN-ENTRY", "DRAWMAN-DRAW", "SCREFF-EXEC",
    "SCREFF-DRAW", "SCREFF-CAPTURE", "NODE-SHARE", "N3WRAP",
};

extern "C" {

void MetricsTable_ResetAll(void) {
    for (int i = 0; i < METRIC_SLOT_COUNT; i++) {
        g_metricsTable[i].value = 0.0f;
    }
}

float MetricsTable_Get(int index) {
    if (MetricSlot_IsOutOfRange(index) == 1) {
        return 0.0f;
    }
    float value = g_metricsTable[index].value;
    float result = 0.0f;
    if (value > result) {
        result = value / 0.016666668f;
    }
    return result;
}
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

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
    OverlayText(1, x, y + 3, "%16s -> %2.5f", s_metricNames[index], ratio);
    return ratio;
}

void Profiler_RecordFrame(int slot, float value) {
    if (MetricSlot_IsOutOfRange(slot) == 1) {
        return;
    }
    g_metricsTable[slot].value += value;
}

#pragma push
#pragma cplusplus on

#include "game/types/MetricSlot.h"

extern "C" {
MetricSlot g_metricsTable[METRIC_SLOT_COUNT];
}
#pragma pop

