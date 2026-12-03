#ifndef GAME_TYPES_BOBITEMWORK_H
#define GAME_TYPES_BOBITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the bobbing items: model 0x82
 * (Item_Tick_NiseMarioCoin; held by fn_80118230, floating on a sine wave in
 * fn_80117E08) and model 0x90 (Item_Tick_BikuriHako, flying by fn_80118858).
 * On a hit they orbit the kart they hit. */
typedef struct BobItemWork BobItemWork;
struct BobItemWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];  /* [0] life / hit registry id, [1] hit pause, [2] settle */
    /* 0x014 */ float phase;  /* bob / spin phase, 0..1 over 240 frames */
    /* 0x018 */ unsigned char pad_018[0x1C];
    /* 0x034 */ Vec anchor;  /* offset from the kart it orbits */
    /* 0x040 */ unsigned char pad_040[0x54];
    /* 0x094 */ void *owner;
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;
};

#endif /* GAME_TYPES_BOBITEMWORK_H */
