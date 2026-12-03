#ifndef GAME_TYPES_CLFLOATCOUNTER_H
#define GAME_TYPES_CLFLOATCOUNTER_H

#include "game/types/clCounterInterface.h"

extern "C" const float lbl_806D4E90; /* 0.0 */

/* Float counter (clFloatCounter of game/FlowScene.h), inline destructor. */
class clFloatCounter : public clCounterInterface {
public:
    float t;
    float value;
    float speed;
    clFloatCounter() : t(lbl_806D4E90), value(lbl_806D4E90), speed(lbl_806D4E90) {}
    virtual ~clFloatCounter() {}
};

#endif
