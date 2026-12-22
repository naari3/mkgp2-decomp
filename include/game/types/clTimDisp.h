#ifndef GAME_TYPES_CLTIMDISP_H
#define GAME_TYPES_CLTIMDISP_H

/* clTimDisp: the speed gauge of the race HUD (game/SpeedHud.cpp). */
#include "game/types/VHolder.h"
#include "game/types/clCDispInterface.h"
class clFloatCounter;
struct GaugeMark;
struct clTimDisp : clCDispInterface {
    int layer;
    int sprites[4];
    int state;
    VHolder<clFloatCounter> slide;
    VHolder<clFloatCounter> digitScale;
    VHolder<clFloatCounter> iconScale;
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
