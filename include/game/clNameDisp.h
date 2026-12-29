#ifndef GAME_CLNAMEDISP_H
#define GAME_CLNAMEDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clNameDisp;
class clNoDisp;

extern "C" {

clNameDisp *clNameDisp_Create(int layer);
clNoDisp *clNoDisp_Create(int layer);

}

/* The player name and card number panels of the race HUD (clNameDisp.cpp). */

#include "game/FlowScene.h"
#include "game/types/TextManager.h"
#include "game/types/clCDispInterface.h"

/* The player's name in the race HUD: the card name with a card in the
 * reader, else the character's name. */
class clNameDisp : public clCDispInterface {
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
    int state;
    int index;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> pop; /* the text scale */
    TextManager *text;
    class TextRenderer *context;
    clNameDisp(int layer_);
    virtual ~clNameDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
};

/* The card number panel. */
class clNoDisp : public clCDispInterface {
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
    int sprite;
    int state;
    int index;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> scale;
    clNoDisp(int layer_);
    virtual ~clNoDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
};

#endif /* GAME_CLNAMEDISP_H */
