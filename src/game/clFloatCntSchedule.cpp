/*
 * clFloatCntSchedule.cpp, 0x801FE8B8..0x801FEBD8: the destructors of
 * clFloatCntSchedule and clFloatCntScheduler, in address order (this unit
 * does not defer code generation). clFloatCntSchedule's is its key
 * function, so the table and record are here.
 *
 * The two interfaces have inline destructors (clCntScheduleInterface.h).
 * This unit is the first in the link that needs them, so the linker keeps
 * its weak copies of both destructors, tables and records: that is why
 * they sit here although no source file defines them. The class data
 * comes out as the target has it (clCntSchedulerInterface,
 * clCntScheduleInterface, clFloatCntSchedule: last named, first emitted).
 *
 * Built with -sym on like the original: every file's functions get a .text
 * section of their own, so the interface destructors (their header) follow
 * this file's functions and VHolder's follow those.
 *
 * The weak ~std::auto_ptr<clFloatCntScheduler> / ~std::auto_ptr<clFloatCntSchedule>
 * need a user in this unit that the linker later dead-stripped (nothing
 * outside references it, so it is not in the DOL). ScheduleOwner below is
 * the smallest such user; it is a reconstruction, not recovered code.
 */

#include "game/types/clFloatCntScheduler.h"

clFloatCntSchedule::~clFloatCntSchedule() {
}

clFloatCntScheduler::~clFloatCntScheduler() {
}

struct ScheduleOwner {
    std::auto_ptr<clFloatCntSchedule> key;
    std::auto_ptr<clFloatCntScheduler> seq;
    ScheduleOwner(int dur, float from, float to, bool loop);
};

ScheduleOwner::ScheduleOwner(int dur, float from, float to, bool loop) {
    key.reset(new clFloatCntSchedule(dur, from, to));
    seq.reset(new clFloatCntScheduler(key.get(), loop));
}
