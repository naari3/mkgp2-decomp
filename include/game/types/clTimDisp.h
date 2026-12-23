#ifndef GAME_TYPES_CLTIMDISP_H
#define GAME_TYPES_CLTIMDISP_H

/* clTimDisp: the speed gauge of the race HUD (game/SpeedHud.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
#include "game/types/clCDispInterface.h"
class clFloatCounter;
struct GaugeMark;
struct clTimDisp : clCDispInterface {
    int layer;
    int sprites[4];
    int state;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> digitScale;
    std::auto_ptr<clFloatCounter> iconScale;
    float value;
    unsigned char showDigits;
    unsigned char low;
    int lastDigit;
    GaugeMark *mark;
    clTimDisp(int layer_);
    ~clTimDisp();
    void SetValue(float v);
    virtual void Update();
    virtual void Draw();
    virtual void SetDelay(int n);
};

#endif /* GAME_TYPES_CLTIMDISP_H */
