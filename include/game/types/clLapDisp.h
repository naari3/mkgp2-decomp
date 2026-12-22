#ifndef GAME_TYPES_CLLAPDISP_H
#define GAME_TYPES_CLLAPDISP_H

/* clLapDisp: the lap counter of the race HUD (game/LapDispControls.cpp). */
#include "game/types/VHolder.h"
#include "game/types/clCDispInterface.h"
class clFloatCounter;
struct clLapDisp : clCDispInterface {
    virtual ~clLapDisp();
    virtual void Update();
    virtual void IsDone();
    virtual void SetTimeout(int);
    int layer;
    int sprites[3];
    int state, position;
    VHolder<clFloatCounter> fade, scale;
    int currentLap, totalLaps, currentLapFloor;
    clLapDisp(int, int);
    void SetCurrentLap(int);
    void SetTotalLaps(int);
};

#endif /* GAME_TYPES_CLLAPDISP_H */
