/* Time of day in seconds from the RTC: DailyClock_GetCurrentSeconds for
 * PlayStats' session times (its argument is not read), and the operation
 * clock (game/types/OperationClockState.h), which times a play from
 * StartTick to CommitDelta and counts on past midnight. */

#include "game/types/OSCalendarTime.h"
#include "dolphin/os.h"

#include "game/os_time.h"

#include "game/types/OperationClockState.h"
#include "game/OperationClockState.h"

void OperationClockState::Reset() {
    state = OPCLOCK_READY;
    start = 0;
    currentSeconds = 0;
    deltaSeconds = 0;
}

int OperationClockState::StartTick() {
    OSCalendarTime t;

    if (state != OPCLOCK_READY) {
        return 0;
    }
    OSTicksToCalendarTime(OSGetTime(), &t);
    state = OPCLOCK_RUNNING;
    start = t.hour * 3600 + t.min * 60 + t.sec;
    return 1;
}

static unsigned int SecondsOfDay() {
    OSCalendarTime t;

    OSTicksToCalendarTime(OSGetTime(), &t);
    return t.hour * 3600 + t.min * 60 + t.sec;
}

int OperationClockState::RefreshCurrent() {
    if (state != OPCLOCK_RUNNING) {
        return 0;
    }
    currentSeconds = SecondsOfDay();
    if (currentSeconds < start) {
        currentSeconds += 86400;
    }
    currentSeconds -= start;
    return 1;
}

/* Stops a running clock and keeps the seconds since its start (across
 * midnight too). 0 when it was not running. */
int OperationClockState::CommitDelta() {
    OSCalendarTime t;

    if (state != OPCLOCK_RUNNING) {
        return 0;
    }
    OSTicksToCalendarTime(OSGetTime(), &t);
    state = OPCLOCK_STOPPED;
    deltaSeconds = t.hour * 3600 + t.min * 60 + t.sec;
    if (deltaSeconds < start) {
        deltaSeconds += 86400;
    }
    deltaSeconds -= start;
    return 1;
}

int DailyClock_GetCurrentSeconds(void *clock) {
    return SecondsOfDay();
}
