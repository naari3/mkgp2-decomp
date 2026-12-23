#ifndef GAME_TYPES_CLRECDISP_H
#define GAME_TYPES_CLRECDISP_H

/* clRecDisp: the lap time records of the race HUD (game/clRecDisp.cpp). */
#include "game/RaceDigitsPrivate.h"
#include "game/types/clCDispInterface.h"
class clRecDisp : public clCDispInterface {
public:
    int layer;
    int sprites[4];
    int state, mode;
    float offset, scale;
    std::auto_ptr<clFloatCounter> slide;
    int lastLap;
    std::list<float> list;   /* one lap time per entry, newest first */
    DigitOwner main, others[5];
    clRecDisp(int, int);
    virtual ~clRecDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetLapTime(int, float);
};

#endif /* GAME_TYPES_CLRECDISP_H */
