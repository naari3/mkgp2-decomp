#ifndef GAME_TYPES_PAKKUNFLOWERWORK_H
#define GAME_TYPES_PAKKUNFLOWERWORK_H

/* The pakkun flower stores its hand and flight state in the common item work area. */
typedef struct PakkunFlowerWork PakkunFlowerWork;
struct PakkunFlowerWork {
    /* 0x000 */ unsigned char thrown;
    /* 0x001 */ unsigned char hits;
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float pace;
    /* 0x018 */ float tether;
    /* 0x01C */ float tetherScale;
    /* 0x020 */ unsigned char pad_020[0x2C];
    /* 0x04C */ struct DrawEffect *fx;
    /* 0x050 */ unsigned char pad_050[0xC];
    /* 0x05C */ struct ItemObject *hand;  /* hand part, ITEM_PAKKUN_FLOWER_HIT */
    /* 0x060 */ unsigned char pad_060[0x1C];
    /* 0x07C */ struct KartDriver *homing;
    /* 0x080 */ unsigned char pad_080[0x10];
    /* 0x090 */ unsigned char spawned;
    /* 0x091 */ unsigned char pad_091[0x3];
    /* 0x094 */ union PakkunFlowerOwner {  /* common owner word; pakkun flower uses the slot index */
        int slot;
        void *pointer;
    } owner;
    /* 0x098 */ struct KartDriver *driver;
    /* 0x09C */ struct KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x4F];
    /* 0x0F0 */ unsigned char aliased;  /* ItemWorkCommon::aliased: hits as another kind */
    /* 0x0F1 */ unsigned char pad_0F1[0x3];
};

#endif /* GAME_TYPES_PAKKUNFLOWERWORK_H */
