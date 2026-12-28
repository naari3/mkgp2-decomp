#ifndef GAME_TYPES_METRICSLOT_H
#define GAME_TYPES_METRICSLOT_H

enum { METRIC_SLOT_COUNT = 48 };


typedef struct MetricSlot {
    float value;
    MetricSlot() : value(0.0f) {}
    ~MetricSlot() {}
} MetricSlot;

extern "C" {
extern MetricSlot g_metricsTable[METRIC_SLOT_COUNT];
}

#endif /* GAME_TYPES_METRICSLOT_H */
