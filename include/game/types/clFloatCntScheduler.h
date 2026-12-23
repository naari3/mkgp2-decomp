#ifndef GAME_TYPES_CLFLOATCNTSCHEDULER_H
#define GAME_TYPES_CLFLOATCNTSCHEDULER_H

/*
 * clFloatCntScheduler (RTTI name at 0x803C2E20): plays a chain of
 * clFloatCntSchedule keyframes through one float Tween. Done and Update are
 * defined in clFloatCntScheduler.cpp, which therefore owns the vtable
 * (0x804EC814) and its RTTI record: Done is the first out-of-line virtual
 * in declaration order (the destructor is declared last but keeps the
 * inherited first slot). The destructor is defined in
 * clFloatCntSchedule.cpp. The base is in clCntScheduleInterface.h.
 *
 * Tween (game/types/Tween.h, the float counter) keeps its
 * dummy-key view: the target has no RTTI record for it in this TU.
 */

#include "game/FlowScene.h"
#include "game/types/clFloatCntSchedule.h"
#include "game/types/Tween.h"

class clFloatCntScheduler : public clCntSchedulerInterface {
public:
    clFloatCntScheduler(clFloatCntSchedule *h, bool l);
    virtual bool Done();
    virtual void Update();
    virtual ~clFloatCntScheduler();
    void Load() {
        float t = cur->to;
        tween->Set(cur->from, t, cur->dur);
        cur = cur->next.get();
    }

    clFloatCntSchedule *head;
    clFloatCntSchedule *cur;
    std::auto_ptr<Tween> tween;
};

#endif /* GAME_TYPES_CLFLOATCNTSCHEDULER_H */
