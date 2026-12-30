#ifndef GAME_TYPES_CLTIMDISP_H
#define GAME_TYPES_CLTIMDISP_H

#include "game/types/clCDispInterface.h"

/* clTimDisp: the time-left display of the race HUD (game/clTimDisp.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
class clFloatCounter;
struct LastSecondsDigit;
struct clTimDisp : clCDispInterface {
    /* state: the race HUD panel's steps (the same in clRecDisp, DigitPanel,
     * clTimDisp and clLapDisp) */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 2 */
        STATE_POP_GROW = 2,    /* the icon scales to 1.2, the digits to 1.08 */
        STATE_POP_SHRINK = 3,  /* and back to 1.0 and 0.9 */
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,   /* Start's delay ran out */
        STATE_HIDDEN = 6
    };
    int layer;
    int sprites[4];
    int state;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> digitScale;
    std::auto_ptr<clFloatCounter> iconScale;
    float timeLeft;  /* seconds, 0..999 */
    unsigned char showDigits;
    unsigned char lastSeconds; /* 6 seconds or less: only the big digit */
    int lastDigit; /* the number lastSecondsDigit was started with; not set by the constructor */
    LastSecondsDigit *lastSecondsDigit;
    clTimDisp(int layer_);
    ~clTimDisp();
    void SetTimeLeft(float v);
    virtual void Update();
    void PickDigitMode(float seconds);
    virtual void Draw();
    virtual void Start(int delay);
};

#endif /* GAME_TYPES_CLTIMDISP_H */
