#ifndef GAME_TYPES_DEMORACELIMITS_H
#define GAME_TYPES_DEMORACELIMITS_H

/* The laps, time limit and lap bonus time of a race (clCSScenePlayDemo.cpp's
 * DEMO, indexed [g_cupId][g_longRoundFlag - 4] by the demo race). */
typedef struct DemoRaceLimits {
    signed char laps;
    char pad1[3];
    float time;
    float bonus;
} DemoRaceLimits;

#endif /* GAME_TYPES_DEMORACELIMITS_H */
