#ifndef GAME_TYPES_CLFALLDISP_H
#define GAME_TYPES_CLFALLDISP_H

#include "game/types/VHolder.h"

class clIntCounter;
struct clFloatCounter;

/* The pulsing "ALL" banner above the face icons (resource 0xC6F),
 * KartDriver::fAllDisp (FAllDisp.cpp). */
class clFAllDisp {
public:
    virtual ~clFAllDisp();
    virtual void _pure() = 0;
    unsigned char visible;
    float x, y;
    VHolder<clIntCounter> fade;
    VHolder<clFloatCounter> slide;
    VHolder<clFloatCounter> scale;

    clFAllDisp();
    void Update();
    void Draw();
};

#endif /* GAME_TYPES_CLFALLDISP_H */
