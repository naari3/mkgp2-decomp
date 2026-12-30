#ifndef GAME_CLRNKDISP_H
#define GAME_CLRNKDISP_H
#include "game/types/clCDispInterface.h"
#include <memory>

struct clRnkDisp;

clRnkDisp *clRnkDisp_Create(int layer);

/* clRnkDisp: the race position of the race HUD (game/clRnkDisp.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
}
class clFloatCounter;
class clIntCounter;
struct clRnkDisp : clCDispInterface {
    /* state: the race HUD panel's steps; the rank leaves with a spin */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 2 */
        STATE_POP = 2,
        STATE_SHOWN = 3,
        STATE_SPIN_OUT = 4,    /* Start: grows to 1.5 while turning once */
        STATE_SHRINK = 5,
        STATE_FADE_OUT = 6,
        STATE_DELAY = 7,       /* never entered: waits for delay to run out, then flashes */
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
    int delay;  /* for STATE_DELAY; never set */
    std::auto_ptr<clFloatCounter> slide, scale, rotation;
    std::auto_ptr<clIntCounter> alpha;
    clRnkDisp(int);
    void SetPosition(int);
};

#endif /* GAME_CLRNKDISP_H */
