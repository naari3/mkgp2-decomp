#ifndef GAME_TYPES_ISESLOT_H
#define GAME_TYPES_ISESLOT_H

struct ItemObject;
struct KartDriver;
struct RaceContextSlot;
typedef struct ISESlot ISESlot;
struct ISESlot {
    /* 0x000 */ float timer;
    /* 0x004 */ unsigned char active;
    /* 0x005 */ unsigned char pending;
    /* 0x006 */ unsigned char pad_006[0x2];
    /* 0x008 */ int state;  /* also: param */
    /* 0x00C */ int subState;
    /* 0x010 */ int kartIdx;
    /* 0x014 */ int typeId;  /* also: kind */
    /* 0x018 */ struct ItemObject *item;
    /* 0x01C */ union {
        struct KartDriver *owner;
        int pairParam;
    };
    /* 0x020 */ union {
        struct RaceContextSlot *target;
        int ctxSlot;
    };
};

#endif /* GAME_TYPES_ISESLOT_H */
