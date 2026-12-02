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
 * recovered code. Deferred generation runs last-first, so its weak helpers
 * come after the destructors defined below it.
 *
 * Built with -sym on like the original: the weak VHolder destructors come
 * from a header, so they go to that header's own .text section and land after
 * every function of this file, while extab keeps generation order. That puts
 * ~clCntSchedulerInterface (defined first, generated last) at the end of
 * extab but before the VHolder destructors in .text, as in the target.
 */

#include "game/types/clFloatCntScheduler.h"

clCntSchedulerInterface::~clCntSchedulerInterface() {
}

struct ScheduleOwner {
    VHolder<clFloatCntSchedule> key;
    VHolder<clFloatCntScheduler> seq;
    ScheduleOwner(int dur, float from, float to, bool loop);
};

ScheduleOwner::ScheduleOwner(int dur, float from, float to, bool loop) {
    key.Reset(new clFloatCntSchedule(dur, from, to));
    seq.Reset(new clFloatCntScheduler(key.p, loop));
}

clCntScheduleInterface::~clCntScheduleInterface() {
}

clFloatCntScheduler::~clFloatCntScheduler() {
}

clFloatCntSchedule::~clFloatCntSchedule() {
}
