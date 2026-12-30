#ifndef GAME_TYPES_LAKITUSTART_H
#define GAME_TYPES_LAKITUSTART_H

struct clNormal3D;

/* The start-countdown Lakitu (0x58 bytes): drops in with the start lights
 * and lifts off when the race starts (LakituStart.cpp). */
/* LakituStart::phase, from the animation frame: the countdown lights
 * 3, 2, 1 (each with sound effect 69) and GO (70); 5 is never used. */
enum LakituStartPhase {
    LAKITU_PHASE_INIT = 0,
    LAKITU_PHASE_DROP = 1,      /* frames 0-119 */
    LAKITU_PHASE_COUNT_3 = 2,   /* 120-179 */
    LAKITU_PHASE_COUNT_2 = 3,   /* 180-239 */
    LAKITU_PHASE_COUNT_1 = 4,   /* 240-299 */
    LAKITU_PHASE_GO = 6
};

struct LakituStart {
    int phase;              /* 0x00 */
    float frame;            /* 0x04 */
    float released;         /* 0x08 */
    float ground;           /* 0x0C */
    float angle;            /* 0x10 */
    float matrix[3][4];     /* 0x14 */
    clNormal3D *model;      /* 0x44 */
    float x, y, z;          /* 0x48 */
    int holdFrames;         /* 0x54 */
    LakituStart(const char *file, int start, float x = 0.0f, float y = 0.0f, float z = 0.0f);
    ~LakituStart();
    unsigned char UpdateCountdown();
    void ReleaseKarts();

    void SetCountdownHoldFrames(int frames);
    int RenderJObjIfWithinRange();
    void HideCountdown();
    inline void ShowCountdownJoint(int i);
};

#endif /* GAME_TYPES_LAKITUSTART_H */
