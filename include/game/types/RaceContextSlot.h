#ifndef GAME_TYPES_RACECONTEXTSLOT_H
#define GAME_TYPES_RACECONTEXTSLOT_H

#include "game/types/Vec.h"

/* One of the 128 race slots used for kart and item targeting. */
struct KartDriver;
struct ItemObject;
typedef struct RaceContextSlot RaceContextSlot;
struct RaceContextSlot {
    /* 0x000 */ int type;  /* also: kind */
    /* 0x004 */ int id;
    /* 0x008 */ int phase;
    /* 0x00C */ int modeTimer;
    /* 0x010 */ float mtx[3][4];
    /* 0x040 */ float srcCopy[3][4];
    /* 0x070 */ union {
        float (*srcMtx)[3][4];
        void *driver;
    };
    /* 0x074 */ Vec pos;
    /* 0x080 */ union {
        struct Vec *srcPos;
        void *position;
    };
    /* 0x084 */ int driverIndex;
    /* 0x088 */ unsigned int word88;
    /* 0x08C */ unsigned int word8C;
    /* 0x090 */ int target;
    /* 0x094 */ int lockedBy;  /* index of the slot locked onto this one (-1: none) */
    /* 0x098 */ int lockCount;
    /* 0x09C */ RaceContextSlot *targetSlot;
    /* 0x0A0 */ float targetDist;
    /* 0x0A4 */ float scale;
    /* 0x0A8 */ struct ItemObject *item;
    /* 0x0AC */ int ownerIndex;
    /* 0x0B0 */ union {
        int ownerLock;
        int state;
    };
    /* 0x0B4 */ struct KartDriver *ownerKart;  /* the kart itself, or the kart that owns the item */
    /* 0x0B8 */ struct KartDriver *targetKart;
#ifdef __cplusplus
    RaceContextSlot();  /* RaceContextSlot_Init */
    ~RaceContextSlot(); /* RaceContextSlot_Dtor */
#endif
};

#endif /* GAME_TYPES_RACECONTEXTSLOT_H */
