#ifndef GAME_TYPES_CLFLOATCNTSCHEDULE_H
#define GAME_TYPES_CLFLOATCNTSCHEDULE_H

/*
 * clCntScheduleInterface / clFloatCntSchedule (RTTI names at 0x803BFFF0 /
 * 0x803C0008): one keyframe of a float schedule (duration, from, to) and the
 * owned link to the next one. The destructors are the key functions; they
 * are defined in clFloatCntSchedule.cpp, which owns both tables (0x804EC1DC,
 * 0x804EC1F4) and RTTI records. Append is defined in clYokome.cpp.
 */

#include "game/FlowScene.h"

class clCntScheduleInterface {
public:
    clCntScheduleInterface(int d) : dur(d) {}
    virtual ~clCntScheduleInterface();

    int dur;
};

class clFloatCntSchedule : public clCntScheduleInterface {
public:
    clFloatCntSchedule(int d, float f, float t) : clCntScheduleInterface(d), from(f), to(t) {}
    virtual ~clFloatCntSchedule();
    void Append(int dur, float to);

    float from;
    float to;
    VHolder<clFloatCntSchedule> next;
};

#endif /* GAME_TYPES_CLFLOATCNTSCHEDULE_H */
