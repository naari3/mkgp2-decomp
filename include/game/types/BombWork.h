#ifndef GAME_TYPES_BOMBWORK_H
#define GAME_TYPES_BOMBWORK_H

/* Work area (ItemObject::work) of the bomb (BombItem_Active.cpp) and the
 * high beam (HighBeamItem.cpp): the shared ItemWorkCommon slots, with their
 * effects from 0x4C (the bomb uses one, the high beam three). */
struct DrawEffect;

typedef struct BombWork BombWork;
struct BombWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ unsigned char pad_014[0x38];
    /* 0x04C */ struct DrawEffect *fx[4];
    /* 0x05C */ unsigned char pad_05C[0x20];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ struct KartDriver *driver;
    /* 0x09C */ struct KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x3];
};

#endif /* GAME_TYPES_BOMBWORK_H */
