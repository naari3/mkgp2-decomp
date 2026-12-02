#ifndef GAME_TYPES_CLFLOATCNTSCHEDULER_H
#define GAME_TYPES_CLFLOATCNTSCHEDULER_H

/*
 * clCntSchedulerInterface / clFloatCntScheduler (RTTI names at 0x803C2E34 /
 * 0x803C2E20): plays a chain of clFloatCntSchedule keyframes through one float Tween.
 * Done and Update are defined in clYokome.cpp, which therefore owns the
 * clFloatCntScheduler __vt__9clCGameKP (0x804EC814) and its RTTI record: Done is the
 * first out-of-line virtual in declaration order (the destructor is declared
 * last but keeps the inherited first slot). Both destructors are defined in
 * clFloatCntSchedule.cpp (__dt__19clFloatCntSchedulerFv, __dt__23clCntSchedulerInterfaceFv), which owns the
 * clCntSchedulerInterface table (0x804EC1C8) and record.
 *
 * Tween (game/types/Tween.h, the float counter) keeps its
 * dummy-key view: the target has no RTTI record for it in this TU.
 */

#include "game/FlowScene.h"
#include "game/types/clFloatCntSchedule.h"
#include "game/types/Tween.h"

class clCntSchedulerInterface {
public:
    clCntSchedulerInterface(bool l) : loop(l) {}
    virtual ~clCntSchedulerInterface();
    virtual bool Done() = 0;
    virtual void Update() = 0;

    bool loop;
};

class clFloatCntScheduler : public clCntSchedulerInterface {
public:
    clFloatCntScheduler(clFloatCntSchedule *h, bool l);
    virtual bool Done();
    virtual void Update();
    virtual ~clFloatCntScheduler();
    void Load() {
        float t = cur->to;
        tween.p->Set(cur->from, t, cur->dur);
        cur = cur->next.p;
    }

    clFloatCntSchedule *head;
    clFloatCntSchedule *cur;
    VHolder<Tween> tween;
};

#endif /* GAME_TYPES_CLFLOATCNTSCHEDULER_H */
