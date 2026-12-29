#ifndef GAME_TYPES_CLTIMERDISP_H
#define GAME_TYPES_CLTIMERDISP_H

/*
 * clTimerDisp: the countdown clock of the card / continue screens (pulsing
 * ring sprites 0xA3..0xA6 plus a two-digit number). Defined in
 * game/TimerDisp.cpp; 0x5C bytes. The card flows share one through
 * g_timerDisp.
 */
struct Sprite;

class clTimerDisp {
public:
    /* digitSet */
    enum DigitSet {
        DIGITS_NORMAL, /* 10 seconds and more */
        DIGITS_HURRY,  /* 6 to 9 seconds */
        DIGITS_LAST    /* 5 seconds and less */
    };
    /* ring: each mode starts with one ring and goes on to the next after
     * the first second */
    enum Ring {
        RING_START,
        RING_LOOP,
        RING_LAST_START, /* the last five seconds */
        RING_LAST_LOOP
    };

    int prio;           /* sprite layer */
    int digitSet;       /* enum DigitSet */
    int ring;           /* enum Ring: which of rings is shown */
    int markSec;        /* the second the current ring started at */
    int sec;            /* whole seconds left, -1 hidden */
    int prevSec;
    float time;         /* seconds left */
    float x, y;
    unsigned char visible;
    Sprite *rings[4];
    Sprite *digitSpr[3];
    short *digits[3][2]; /* the two digit channels of each digit sprite */

    clTimerDisp();
    ~clTimerDisp();
    void Reset();
    void Draw();
    void SetTime(float t);
};

#endif /* GAME_TYPES_CLTIMERDISP_H */
