/*
 * Daily clock / operation clock helpers, 0x8008C930..0x8008CB3C.
 */

#include "game/types/OSCalendarTime.h"

#include "game/os_time.h"
extern "C" void OSTicksToCalendarTime(long long ticks, OSCalendarTime *td); /* dolphin/os.h needs MSL's stdarg.h, not on the game units' include path */

#include "game/types/OperationClockState.h"
#include "game/OperationClockState.h"

static inline unsigned int SecondsOfDay(void) {
    OSCalendarTime t;

    OSTicksToCalendarTime(OSGetTime(), &t);
    return t.hour * 3600 + t.min * 60 + t.sec;
}


int DailyClock_GetCurrentSeconds(void *clock) {
    return SecondsOfDay();
}

int OperationClockState_CommitDelta(OperationClockState *st) {
    OSCalendarTime t;

    if (st->state != OPCLOCK_RUNNING) {
        return 0;
    }
    OSTicksToCalendarTime(OSGetTime(), &t);
    st->state = OPCLOCK_STOPPED;
    st->deltaSeconds = t.hour * 3600 + t.min * 60 + t.sec;
    if (st->deltaSeconds < st->start) {
        st->deltaSeconds += 86400;
    }
    st->deltaSeconds -= st->start;
    return 1;
}

int OperationClockState_RefreshCurrent(OperationClockState *st) {
    if (st->state != OPCLOCK_RUNNING) {
        return 0;
    }
    st->currentSeconds = SecondsOfDay();
    if (st->currentSeconds < st->start) {
        st->currentSeconds += 86400;
    }
    st->currentSeconds -= st->start;
    return 1;
}

int OperationClockState_StartTick(OperationClockState *st) {
    OSCalendarTime t;

    if (st->state != OPCLOCK_READY) {
        return 0;
    }
    OSTicksToCalendarTime(OSGetTime(), &t);
    st->state = OPCLOCK_RUNNING;
    st->start = t.hour * 3600 + t.min * 60 + t.sec;
    return 1;
}


void OperationClockState_Reset(OperationClockState *st) {
    st->state = OPCLOCK_READY;
    st->start = 0;
    st->currentSeconds = 0;
    st->deltaSeconds = 0;
}
