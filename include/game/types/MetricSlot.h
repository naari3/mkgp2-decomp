#ifndef GAME_TYPES_METRICSLOT_H
#define GAME_TYPES_METRICSLOT_H

enum { METRIC_SLOT_COUNT = 48 };

#ifdef __cplusplus
extern "C" const float lbl_806D2478;
#endif

typedef struct MetricSlot {
    float value;
#ifdef __cplusplus
    MetricSlot() : value(lbl_806D2478) {}
    ~MetricSlot() {}
#endif
} MetricSlot;

#ifdef __cplusplus
extern "C" {
#endif
extern MetricSlot g_metricsTable[METRIC_SLOT_COUNT];
#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_METRICSLOT_H */
