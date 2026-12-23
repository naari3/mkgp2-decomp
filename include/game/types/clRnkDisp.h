#ifndef GAME_TYPES_CLRNKDISP_H
#define GAME_TYPES_CLRNKDISP_H

/* clRnkDisp: the race position of the race HUD (game/clRnkDisp.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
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
    std::auto_ptr<clFloatCounter> fade, scale, rotation;
    std::auto_ptr<clIntCounter> alpha;
    clRnkDisp(int);
    void SetPosition(int);
};

#endif /* GAME_TYPES_CLRNKDISP_H */
