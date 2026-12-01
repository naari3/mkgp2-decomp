/*
 * clFloatCntSchedule.cpp, 0x801FE8B8..0x801FEBD8: the out-of-line
 * destructors of clFloatCntSchedule, clFloatCntScheduler and their two
 * interfaces (game/types/clFloatCntSchedule.h, clFloatCntScheduler.h), so this
 * TU owns the clCntSchedulerInterface, clCntScheduleInterface and
 * clFloatCntSchedule tables and records.
 *
 * The weak ~VHolder<clFloatCntScheduler> / ~VHolder<clFloatCntSchedule> that
 * follow them in the target need a user in this TU that the linker later
 * dead-stripped (nothing outside references it, so it is not in the DOL).
 * ScheduleOwner below is the smallest such user; it is a reconstruction, not
 * recovered code. It must stay first: deferred generation runs last-first,
 * and its weak helpers have to come after the destructors.
 */

#include "game/types/clFloatCntScheduler.h"

struct ScheduleOwner {
    VHolder<clFloatCntSchedule> key;
    VHolder<clFloatCntScheduler> seq;
    ScheduleOwner(int dur, float from, float to, bool loop);
};

ScheduleOwner::ScheduleOwner(int dur, float from, float to, bool loop) {
    key.Reset(new clFloatCntSchedule(dur, from, to));
    seq.Reset(new clFloatCntScheduler(key.p, loop));
}

clCntSchedulerInterface::~clCntSchedulerInterface() {
}

clCntScheduleInterface::~clCntScheduleInterface() {
}

clFloatCntScheduler::~clFloatCntScheduler() {
}

clFloatCntSchedule::~clFloatCntSchedule() {
}
