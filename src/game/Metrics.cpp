/* The debug profiler's table, 0x80039B1C..0x80039E10: one time per slot
 * (SYSTEM, RENDER, ... METRIC_SLOT_COUNT), recorded each frame and printed
 * with the slot names as a share of a frame. */
#include "game/Metrics.h"
#include "game/ProfilerMetrics.h"
#include "game/types/MetricSlot.h"
#include "game/Profiler.h"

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
MetricSlot g_metricsTable[METRIC_SLOT_COUNT];
}

extern "C" void Profiler_RecordFrame(int slot, float value) {
    if (MetricSlot_IsOutOfRange(slot) == 1) {
        return;
    }
    g_metricsTable[slot].value += value;
}

/* Prints one metric's last time as a share of a 60 Hz frame ("name ->
 * ratio", text only, no bar) and returns the share; 0 for a bad index. */
float Profiler_DrawBar(int x, int y, int index) {
    float value;

    if (MetricSlot_IsOutOfRange(index) == 1) {
        return 0.0f;
    }
    float ratio = 0.0f;
    value = g_metricsTable[index].value;
    if (value > ratio) {
        ratio = value / (1.0f / 60.0f);
    }
    OverlayText(1, x, y + 3, "%16s -> %2.5f", s_metricNames[index], ratio);
    return ratio;
}

/* A metric in frames (its seconds x 60); 0 out of range or when not
 * positive. */
float MetricsTable_Get(int index) {
    if (MetricSlot_IsOutOfRange(index) == 1) {
        return 0.0f;
    }
    float value = g_metricsTable[index].value;
    float result = 0.0f;
    if (value > result) {
        result = value / (1.0f / 60.0f);
    }
    return result;
}

void MetricsTable_ResetAll() {
    for (int i = 0; i < METRIC_SLOT_COUNT; i++) {
        g_metricsTable[i].value = 0.0f;
    }
}
