#ifndef GAME_OPERATIONCLOCKSTATE_H
#define GAME_OPERATIONCLOCKSTATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

/* The operation clock (g_operationClock, OperationClockState.cpp): times
 * a play in seconds for the play-time statistics (Backup.cpp adds
 * deltaSeconds to the total). */
/* OperationClockState::state: Reset makes it READY, StartTick RUNNING (from
 * READY only), CommitDelta STOPPED (from RUNNING only, keeping the seconds
 * since the start). */
enum OperationClockPhase {
    OPCLOCK_READY = 1,
    OPCLOCK_RUNNING = 2,
    OPCLOCK_STOPPED = 3
};

typedef struct OperationClockState OperationClockState;
struct OperationClockState {
    /* 0x000 */ int state;
    /* 0x004 */ unsigned int start;
    /* 0x008 */ unsigned int currentSeconds;
    /* 0x00C */ unsigned int deltaSeconds;

    int CommitDelta();
    int RefreshCurrent();
    int StartTick();
    void Reset();
};

extern "C" {

int DailyClock_GetCurrentSeconds(void *clock);

}

#endif /* GAME_OPERATIONCLOCKSTATE_H */
