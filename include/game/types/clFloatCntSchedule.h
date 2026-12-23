#ifndef GAME_TYPES_CLFLOATCNTSCHEDULE_H
#define GAME_TYPES_CLFLOATCNTSCHEDULE_H

/*
 * clFloatCntSchedule (RTTI name at 0x803C0008): one keyframe of a float
 * schedule (duration, from, to) and the owned link to the next one. Its
 * destructor is the key function, defined in clFloatCntSchedule.cpp, which
 * owns the table (0x804EC1F4) and record. Append is defined in
 * clFloatCntScheduler.cpp. The base is in clCntScheduleInterface.h.
 */

#include "game/FlowScene.h"
#include "game/types/clCntScheduleInterface.h"

class clFloatCntSchedule : public clCntScheduleInterface {
public:
    clFloatCntSchedule(int d, float f, float t) : clCntScheduleInterface(d), from(f), to(t) {}
    virtual ~clFloatCntSchedule();
    void Append(int dur, float to);

    float from;
    float to;
    std::auto_ptr<clFloatCntSchedule> next;
};

#endif /* GAME_TYPES_CLFLOATCNTSCHEDULE_H */
