#ifndef GAME_TYPES_CLTIMERDISP_H
#define GAME_TYPES_CLTIMERDISP_H

/*
 * clTimerDisp: the countdown clock of the card / continue screens (pulsing
 * ring sprites 0xA3..0xA6 plus a two-digit number). Defined in
 * game/TimerDisp.cpp; 0x5C bytes. The card flows share one through
 * g_flowCardFader.
 */
struct Sprite;

class clTimerDisp {
public:
    int prio;           /* sprite layer */
    int digitSet;       /* 0: 10 s and more, 1: 6..9 s, 2: 5 s and less */
    int ring;           /* rings[] shown; 2..3 in the last five seconds */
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
