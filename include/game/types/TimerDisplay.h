#ifndef GAME_TYPES_TIMERDISPLAY_H
#define GAME_TYPES_TIMERDISPLAY_H

/* The jump-distance game's distance readout (clCGameDN): seven digit and
 * label sprites. The constructor is at the top of clCGameDN.cpp;
 * once the run is over the readout slides off screen. */
struct ResCtrl;

struct TimerDisplay {
    int value;              /* 0x00 the distance shown */
    int target;             /* 0x04 the distance to reach */
    unsigned char exiting;  /* 0x08 */
    float slide;            /* 0x0C */
    int digits[7];          /* 0x10 sprite handles */
    TimerDisplay(int target);
    void CreatePart(ResCtrl &desc, int i);
    void CreateDigit(ResCtrl &desc, int i, int resId);
    ~TimerDisplay();
    void UpdateDigits();
    void Exit();
};

#endif /* GAME_TYPES_TIMERDISPLAY_H */
