#ifndef GAME_TYPES_CLFLOATCOUNTER_H
#define GAME_TYPES_CLFLOATCOUNTER_H

#define CLCOUNTERS_INLINE_BASE_DTOR
#include "game/types/clCounterInterface.h"

/* Float counter (clFloatCounter of game/FlowScene.h), inline destructor. */
class clFloatCounter : public clCounterInterface {
public:
    float t;
    float value;
    float speed;
    clFloatCounter() : t(0.0f), value(0.0f), speed(0.0f) {}
    virtual ~clFloatCounter() {}
};

#endif
