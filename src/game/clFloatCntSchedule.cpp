/*
 * clFloatCntSchedule.cpp, 0x801FE8B8..0x801FEBD8: a file whose own functions
 * the linker dropped. What is left is what they made the compiler write:
 * the inline destructors of clFloatCntSchedule, clFloatCntScheduler, their two
 * interfaces and the two auto_ptrs, and three tables with their records. This
 * unit is the first in the link that needs them, so its weak copies are kept.
 *
 * It is not the end of clMnSetting.cpp: the destructors come after
 * clMnCardInfo's in .text and in extab, which asks for the owner at the top of
 * that file, and then the tables come in front of clMnCardInfo's.
 *
 * -sym on gives every file's functions a .text section of their own, so
 * the interface destructors (their header) follow the two classes' and
 * std::auto_ptr's follow those.
 *
 * ASSUMED: ScheduleOwner, the smallest user that gives this order of tables and
 * destructors (the constructor written in front of the destructor, deferred).
 */

#include "game/types/clFloatCntScheduler.h"

struct ScheduleOwner {
    std::auto_ptr<clFloatCntSchedule> key;
    std::auto_ptr<clFloatCntScheduler> seq;
    ScheduleOwner(int dur, float from, float to, bool loop);
    ~ScheduleOwner();
};

ScheduleOwner::ScheduleOwner(int dur, float from, float to, bool loop) {
    key.reset(new clFloatCntSchedule(dur, from, to));
    seq.reset(new clFloatCntScheduler(key.get(), loop));
}

ScheduleOwner::~ScheduleOwner() {}
