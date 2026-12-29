#ifndef GAME_CLFLOATCNTSCHEDULER_H
#define GAME_CLFLOATCNTSCHEDULER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

int Fraction_GetDigit(int value, int pos);

}

/*
 * clFloatCntScheduler (RTTI name at 0x803C2E20): plays a chain of
 * clFloatCntSchedule keyframes through one clFloatCounter. Done and Update are
 * defined in clFloatCntScheduler.cpp, which therefore owns the vtable
 * (0x804EC814) and its RTTI record: Done is the first out-of-line virtual
 * in declaration order (the destructor is declared last but keeps the
 * inherited first slot). The destructor is inline
 * (the linker keeps
 * clFloatCntSchedule.cpp's). The base is in clCntScheduleInterface.h.
 */

#include "game/FlowScene.h"
#include "game/types/clFloatCntSchedule.h"
#include "game/types/clCounters.h"

class clFloatCntScheduler : public clCntSchedulerInterface {
public:
    clFloatCntScheduler(clFloatCntSchedule *h, bool l);
    virtual bool Done();
    virtual void Update();
    virtual ~clFloatCntScheduler() {}
    void Load() {
        float t = cur->to;
        tween->Set(cur->from, t, cur->dur);
        cur = cur->next.get();
    }

    clFloatCntSchedule *head;
    clFloatCntSchedule *cur;
    std::auto_ptr<clFloatCounter> tween;
};

#endif /* GAME_CLFLOATCNTSCHEDULER_H */
