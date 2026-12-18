#ifndef GAME_TYPES_CLRNKDISP_H
#define GAME_TYPES_CLRNKDISP_H

/* clRnkDisp: the race position of the race HUD (game/clRnkDisp.cpp). */
#include "game/types/VHolder.h"
#include "game/types/clCDispInterface.h"
class clFloatCounter;
class clIntCounter;
struct clRnkDisp : clCDispInterface {
    virtual ~clRnkDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Finish();
    int layer;
    int sprites[2];
    int state, position;
    float offset;
    int countdown;
    VHolder<clFloatCounter> fade, scale, rotation;
    VHolder<clIntCounter> alpha;
    clRnkDisp(int);
    void SetPosition(int);
};

#endif /* GAME_TYPES_CLRNKDISP_H */
