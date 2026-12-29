#ifndef GAME_CLRNKDISP_H
#define GAME_CLRNKDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clRnkDisp;

extern "C" {

clRnkDisp *clRnkDisp_Create(int layer);

}

#include "game/types/clCDispInterface.h"

/* clRnkDisp: the race position of the race HUD (game/clRnkDisp.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
class clFloatCounter;
class clIntCounter;
struct clRnkDisp : clCDispInterface {
    /* state: the race HUD panel's steps; the rank leaves with a spin */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP = 2,
        STATE_SHOWN = 3,
        STATE_SPIN_OUT = 4,    /* Finish: grows to 1.5 while turning once */
        STATE_SHRINK = 5,
        STATE_FADE_OUT = 6,
        STATE_DELAY = 7,       /* counts countdown down, then fades in */
        STATE_HIDDEN = 8
    };
    virtual ~clRnkDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    int layer;
    int sprites[2];
    int state, position;
    float offset;
    int countdown;
    std::auto_ptr<clFloatCounter> slide, scale, rotation;
    std::auto_ptr<clIntCounter> alpha;
    clRnkDisp(int);
    void SetPosition(int);
};

#endif /* GAME_CLRNKDISP_H */
