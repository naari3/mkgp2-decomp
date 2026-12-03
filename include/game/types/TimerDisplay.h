#ifndef GAME_TYPES_TIMERDISPLAY_H
#define GAME_TYPES_TIMERDISPLAY_H

struct SpriteHandle;

/* The jump-distance game's distance readout (clCGameDN): seven digit and
 * label sprites. The constructor is JumpDistanceMode_InitTimerDisplay.c;
 * once the run is over the readout slides off screen. */
struct TimerDisplay {
    int value;              /* 0x00 the distance shown */
    int target;             /* 0x04 the distance to reach */
    unsigned char exiting;  /* 0x08 */
    float slide;            /* 0x0C */
    SpriteHandle *digits[7];
    TimerDisplay(int target);
    ~TimerDisplay();
};

#endif /* GAME_TYPES_TIMERDISPLAY_H */
