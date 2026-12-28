#ifndef GAME_TYPES_DOSSUNWORK_H
#define GAME_TYPES_DOSSUNWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the Dossun (Thwomp) item, ITEM_DOSSUN
 * (Item_Tick_Dossun, Item_Dossun_State1And2_HeldOrFly,
 * Item_Dossun_State2_Drop). */
typedef struct DossunWork DossunWork;
struct DossunWork {
    /* 0x000 */ unsigned char landed;
    /* 0x001 */ unsigned char hitKart;
    /* 0x002 */ unsigned char stopped;
    /* 0x003 */ unsigned char buildMtx;
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float groundY;
    /* 0x018 */ union {
        float tetherScale;  /* pulled back to the kart */
        float spinDir;      /* knocked by an item: -1 or 1, tumbles about X */
        float height;       /* flying: height risen since the ground */
        float yaw;          /* dropping: the heading it turns to */
    } u18;
    /* 0x01C */ unsigned char pad_01C[0x74];
    /* 0x090 */ unsigned char active;
    /* 0x091 */ unsigned char pad_091[0x7];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x3];
    /* 0x0A4 */ Vec dir;
};

#endif /* GAME_TYPES_DOSSUNWORK_H */
