#ifndef GAME_TYPES_METRICSLOT_H
#define GAME_TYPES_METRICSLOT_H

/* The debug profiler's slots (g_metricsTable, ScopedTimer, Profiler_DrawBar),
 * named after the labels Metrics.cpp draws for them (MIYOSHI .. MIYAZAKI
 * are people's names). */
enum MetricId {
    METRIC_SYSTEM = 0,
    METRIC_RENDER = 1,
    METRIC_DRAW = 2,
    METRIC_MAP = 3,
    METRIC_MODEL = 4,
    METRIC_EFFECT = 5,
    METRIC_NOWJOB = 6,
    METRIC_MIYOSHI = 7,
    METRIC_YAMANA = 8,
    METRIC_HIDAKA = 9,
    METRIC_YOKOME = 10,
    METRIC_MIYAZAKI = 11,
    METRIC_FONT = 12,
    METRIC_SPRITE = 13,
    METRIC_ITEM = 14,
    METRIC_ANIM = 15,
    METRIC_GRCHK = 16,
    METRIC_LOAD = 17,
    METRIC_SHADOW = 18,
    METRIC_ALLOC = 19,
    METRIC_DRAWMAN = 20,
    METRIC_BACKUPBUFFER = 21,
    METRIC_KART_EXEC = 22,
    METRIC_KART_DRAW = 23,
    METRIC_KART_MOTION = 24,
    METRIC_EFFECT_EXEC = 25,
    METRIC_EFFECT_DRAW = 26,
    METRIC_EFFECT_MOTION = 27,
    METRIC_ITEM_EXEC = 28,
    METRIC_ITEM_DRAW = 29,
    METRIC_ITEM_MOTION = 30,
    METRIC_MAP_EXEC = 31,
    METRIC_MAP_DRAW = 32,
    METRIC_MAP_EFFECT = 33,
    METRIC_MAP_OBJ_EXEC = 34,
    METRIC_MAP_OBJ_DRAW = 35,
    METRIC_ITEMBOX = 36,
    METRIC_COIN = 37,
    METRIC_NETWORK = 38,
    METRIC_ENEMY = 39,
    METRIC_PLAYER = 40,
    METRIC_DRAWMAN_ENTRY = 41,
    METRIC_DRAWMAN_DRAW = 42,
    METRIC_SCREFF_EXEC = 43,
    METRIC_SCREFF_DRAW = 44,
    METRIC_SCREFF_CAPTURE = 45,
    METRIC_NODE_SHARE = 46,
    METRIC_N3WRAP = 47,
    METRIC_SLOT_COUNT = 48
};

typedef struct MetricSlot {
    float value;
    MetricSlot() : value(0.0f) {}
    ~MetricSlot() {}
} MetricSlot;

extern "C" {
extern MetricSlot g_metricsTable[METRIC_SLOT_COUNT];
}

#endif /* GAME_TYPES_METRICSLOT_H */
