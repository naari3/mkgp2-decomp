#ifndef GAME_TYPES_CLLAPDISP_H
#define GAME_TYPES_CLLAPDISP_H

#include "game/types/clCDispInterface.h"

/* clLapDisp: the lap counter of the race HUD (game/LapDispControls.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
class clFloatCounter;
struct clLapDisp : clCDispInterface {
    /* state: the race HUD panel's steps (the same in clRecDisp, DigitPanel,
     * clTimDisp and clLapDisp) */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 2 */
        STATE_POP_GROW = 2,    /* scales to 1.2 */
        STATE_POP_SHRINK = 3,  /* and back to 1.0 */
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,   /* Start's delay ran out */
        STATE_HIDDEN = 6
    };
    virtual ~clLapDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    int layer;
    int sprites[3];
    int state;
    int gameMode;  /* g_gameMode when created: the row of sLapDispBasePos (all three alike) */
    std::auto_ptr<clFloatCounter> slide, scale;
    int currentLap, totalLaps, minLap;
    clLapDisp(int, int);
    void SetCurrentLap(int);
    void SetTotalLaps(int);
};

#endif /* GAME_TYPES_CLLAPDISP_H */
