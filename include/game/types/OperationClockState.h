#ifndef GAME_TYPES_OPERATIONCLOCKSTATE_H
#define GAME_TYPES_OPERATIONCLOCKSTATE_H

/* Merged from 3 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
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
};

#endif /* GAME_TYPES_OPERATIONCLOCKSTATE_H */
