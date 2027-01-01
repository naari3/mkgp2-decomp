#ifndef GAME_TYPES_RACECONTEXTSLOT_H
#define GAME_TYPES_RACECONTEXTSLOT_H

#include "game/types/Vec.h"

/* RaceContextSlot::type: the kart slot a KartDriver was made for
 * (KartDriver::InitModels's id: 0-3 the race karts, 4 the time-attack ghost, 6 a
 * CPU kart), or an item. Items home in on and lock onto the race karts and
 * the CPU karts. */
enum RaceSlotType {
    RACESLOT_FREE = -1,
    RACESLOT_KART_FIRST = 0,
    RACESLOT_KART_LAST = 3,
    RACESLOT_TA_GHOST = 4,
    RACESLOT_CPU_KART = 6,
    RACESLOT_ITEM = 7
};

/* RaceContextSlot::id of an item slot, as ItemTracker gives it. */
enum RaceSlotItemId {
    RACESLOT_ID_TRACKER = 0xD,  /* any tracked item but the Boo */
    RACESLOT_ID_TERESA = 0xE
};

/* RaceContextSlot::phase. An item that locks on sets its own slot to
 * LOCKED; a tracker marks the kart it caught, which no other item may then
 * acquire until phase is back to NONE (480 frames for a tracker, until
 * cleared for the Boo). */
enum RaceSlotPhase {
    RACESLOT_PHASE_NONE = 0,
    RACESLOT_PHASE_CAUGHT = 1,
    RACESLOT_PHASE_CAUGHT_BY_TERESA = 2,
    RACESLOT_PHASE_LOCKED = 3
};

/* One of the 128 race slots used for kart and item targeting. */
struct KartDriver;
struct ItemObject;
typedef struct RaceContextSlot RaceContextSlot;
struct RaceContextSlot {
    /* 0x000 */ int type;
    /* 0x004 */ int id;
    /* 0x008 */ int phase;
    /* 0x00C */ int phaseTimer;  /* frames until phase goes back to NONE (480 for a tracker's catch) */
    /* 0x010 */ float mtx[3][4];
    /* 0x040 */ float srcCopy[3][4];
    /* 0x070 */ float (*srcMtx)[4];
    /* 0x074 */ Vec pos;
    /* 0x080 */ struct Vec *srcPos;
    /* 0x084 */ int driverIndex;  /* the kart's index, -1 for an item; nothing reads it */
    /* 0x088 */ unsigned int word88;  /* word88, word8C: cleared with the slot, never read */
    /* 0x08C */ unsigned int word8C;
    /* 0x090 */ int target;
    /* 0x094 */ int lockedBy;  /* index of the slot locked onto this one (-1: none) */
    /* 0x098 */ int lockCount;
    /* 0x09C */ RaceContextSlot *targetSlot;
    /* 0x0A0 */ float targetDist;  /* of the nearest target found this frame: 10000 at its start, 0 when the target locks this kart too (TryAcquireTarget) */
    /* 0x0A4 */ float scale;
    /* 0x0A8 */ struct ItemObject *item;
    /* 0x0AC */ int ownerIndex;
    /* 0x0B0 */ union {
        int ownerLock;
        int state;
    };
    /* 0x0B4 */ struct KartDriver *ownerKart;  /* the kart itself, or the kart that owns the item */
    /* 0x0B8 */ struct KartDriver *targetKart;
    RaceContextSlot();
    ~RaceContextSlot();
    void Clear();
    unsigned char IsAlive();
    void FollowSource();
    void SetTarget(int index) { target = index; }
    void TryLock(int index, RaceContextSlot *other, float radius);

    int TryAcquireTarget(float maxDist, float halfAngle, int selfIndex, int targetIndex, RaceContextSlot *target);

    int GetScaledForward(RaceContextSlot *target, Vec *out, float scale);

    /* One of the four race karts. */
    bool IsRaceKart() const { return (unsigned int)type <= RACESLOT_KART_LAST; }
};

#endif /* GAME_TYPES_RACECONTEXTSLOT_H */
