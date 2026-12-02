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
    /* 0x008 */ union {
        int phase;
        unsigned int word08;
    };
    /* 0x00C */ union {
        int modeTimer;
        unsigned int word0C;
    };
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
    /* 0x084 */ union {
        int driverIndex;
        int index84;
    };
    /* 0x088 */ unsigned int word88;
    /* 0x08C */ unsigned int word8C;
    /* 0x090 */ union {
        int target;
        int index90;
    };
    /* 0x094 */ int index94;
    /* 0x098 */ int lockCount;
    /* 0x09C */ union {
        RaceContextSlot *targetSlot;
        RaceContextSlot *word9C;
    };
    /* 0x0A0 */ float targetDist;
    /* 0x0A4 */ float scale;
    /* 0x0A8 */ struct ItemObject *item;
    /* 0x0AC */ union {
        int ownerIndex;
        int indexAC;
    };
    /* 0x0B0 */ union {
        int ownerLock;
        int state;
    };
    /* 0x0B4 */ union {
        struct KartDriver *ownerKart;  /* the kart itself, or the kart that owns the item */
        struct KartDriver *payloadB4;
    };
    /* 0x0B8 */ union {
        struct KartDriver *targetKart;
        struct KartDriver *wordB8;
    };
};

#endif /* GAME_TYPES_RACECONTEXTSLOT_H */
