#ifndef GAME_TYPES_CLRECDISP_H
#define GAME_TYPES_CLRECDISP_H

/* clRecDisp: the lap time records of the race HUD (game/clRecDisp.cpp). */
#include "game/RaceDigitsPrivate.h"
#include "game/types/clCDispInterface.h"
class clRecDisp : public clCDispInterface {
public:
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
    int layer;
    int sprites[4];
    int state;
    int gameMode;  /* g_gameMode when created; not read */
    float offset, scale;
    std::auto_ptr<clFloatCounter> slide;
    int lastLap;
    std::list<float> lapTimes;   /* newest first */
    DigitOwner totalPanel, lapPanels[5];
    clRecDisp(int, int);
    virtual ~clRecDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetLapTime(int, float);
    void ShowHudSprites(int variant);
};

#endif /* GAME_TYPES_CLRECDISP_H */
