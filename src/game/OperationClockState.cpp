/* Time of day in seconds from the RTC: DailyClock_GetCurrentSeconds for
 * PlayStats' session times (its argument is not read), and the operation
 * clock (game/types/OperationClockState.h), which times a play from
 * StartTick to CommitDelta and counts on past midnight. */

#include "game/types/OSCalendarTime.h"
#include "dolphin/os.h"

#include "game/os_time.h"

#include "game/types/OperationClockState.h"
#include "game/OperationClockState.h"

static inline unsigned int SecondsOfDay() {
    OSCalendarTime t;

    OSTicksToCalendarTime(OSGetTime(), &t);
    return t.hour * 3600 + t.min * 60 + t.sec;
}

int DailyClock_GetCurrentSeconds(void *clock) {
    return SecondsOfDay();
}

int OperationClockState::CommitDelta() {
    OSCalendarTime t;

    if (this->state != OPCLOCK_RUNNING) {
        return 0;
    }
    OSTicksToCalendarTime(OSGetTime(), &t);
    this->state = OPCLOCK_STOPPED;
    this->deltaSeconds = t.hour * 3600 + t.min * 60 + t.sec;
    if (this->deltaSeconds < this->start) {
        this->deltaSeconds += 86400;
    }
    this->deltaSeconds -= this->start;
    return 1;
}

int OperationClockState::RefreshCurrent() {
    if (this->state != OPCLOCK_RUNNING) {
        return 0;
    }
    this->currentSeconds = SecondsOfDay();
    if (this->currentSeconds < this->start) {
        this->currentSeconds += 86400;
    }
    this->currentSeconds -= this->start;
    return 1;
}

int OperationClockState::StartTick() {
    OSCalendarTime t;

    if (this->state != OPCLOCK_READY) {
        return 0;
    }
    OSTicksToCalendarTime(OSGetTime(), &t);
    this->state = OPCLOCK_RUNNING;
    this->start = t.hour * 3600 + t.min * 60 + t.sec;
    return 1;
}

void OperationClockState::Reset() {
    this->state = OPCLOCK_READY;
    this->start = 0;
    this->currentSeconds = 0;
    this->deltaSeconds = 0;
}
