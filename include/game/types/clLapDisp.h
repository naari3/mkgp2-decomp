#ifndef GAME_TYPES_CLLAPDISP_H
#define GAME_TYPES_CLLAPDISP_H

/* clLapDisp: the lap counter of the race HUD (game/LapDispControls.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
#include "game/types/clCDispInterface.h"
class clFloatCounter;
struct clLapDisp : clCDispInterface {
    /* state: the race HUD panel's steps (the same in clRecDisp, DigitPanel,
     * clTimDisp and clLapDisp) */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP_GROW = 2,    /* scales to 1.2 */
        STATE_POP_SHRINK = 3,  /* and back to 1.0 */
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,   /* Start's delay ran out */
        STATE_HIDDEN = 6
    };
    virtual ~clLapDisp();
    virtual void Update();
    virtual void IsDone();
    virtual void SetTimeout(int);
    int layer;
    int sprites[3];
    int state, position;
    std::auto_ptr<clFloatCounter> fade, scale;
    int currentLap, totalLaps, currentLapFloor;
    clLapDisp(int, int);
    void SetCurrentLap(int);
    void SetTotalLaps(int);
};

#endif /* GAME_TYPES_CLLAPDISP_H */
