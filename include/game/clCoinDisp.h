#ifndef GAME_CLCOINDISP_H
#define GAME_CLCOINDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clCoinDisp;

extern "C" {

clCoinDisp *clCoinDisp_Create(int layer);
void clCoinDisp_Load(void);

}

#include "game/types/clCDispInterface.h"

/* clCoinDisp: the coin counter of the race HUD (game/clCoinDisp.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
class clFloatCounter;
class clCoinDisp : public clCDispInterface {
public:
    /* state: the race HUD panel's steps, as in clCrsDisp */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP = 2,
        STATE_SHOWN = 3,
        STATE_SLIDE_OUT = 4,
        STATE_HIDDEN = 5
    };
    int layer;
    int sprites[6];
    int state;
    int coins;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> zoom;
    clCoinDisp(int layer_);
    virtual ~clCoinDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetCoins(int v);
};

#endif /* GAME_CLCOINDISP_H */
