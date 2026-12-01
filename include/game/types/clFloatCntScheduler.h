#ifndef GAME_TYPES_CLFLOATCNTSCHEDULER_H
#define GAME_TYPES_CLFLOATCNTSCHEDULER_H

/*
 * clCntSchedulerInterface / clFloatCntScheduler (RTTI names at 0x803C2E34 /
 * 0x803C2E20): plays a chain of FadeKey keyframes through one float Tween.
 * Done and Update are defined in clYokome.cpp, which therefore owns the
 * clFloatCntScheduler vtable (0x804EC814) and both RTTI records. The inline
 * destructors are also emitted weak by the countdown TU (fn_801FE970,
 * dtor_801FEA70), together with the weak clCntSchedulerInterface table
 * (0x804EC1C8) that the linker keeps from there.
 *
 * Tween (game/types/Tween.h, the float counter) and FadeKey keep their
 * dummy-key views: the target has no RTTI records for them in this TU.
 */

#include "game/FlowScene.h"
#include "game/types/FadeKey.h"
#include "game/types/Tween.h"

class clCntSchedulerInterface {
public:
    clCntSchedulerInterface(bool l) : loop(l) {}
    virtual ~clCntSchedulerInterface() {}
    virtual bool Done() = 0;
    virtual void Update() = 0;

    bool loop;
};

class clFloatCntScheduler : public clCntSchedulerInterface {
public:
    clFloatCntScheduler(FadeKey *h, bool l);
    virtual ~clFloatCntScheduler() {}
    virtual bool Done();
    virtual void Update();
    void Load() {
        float t = cur->to;
        tween.p->Set(cur->from, t, cur->dur);
        cur = cur->next.p;
    }

    FadeKey *head;
    FadeKey *cur;
    VHolder<Tween> tween;
};

#endif /* GAME_TYPES_CLFLOATCNTSCHEDULER_H */
