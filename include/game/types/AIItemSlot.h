#ifndef GAME_TYPES_AIITEMSLOT_H
#define GAME_TYPES_AIITEMSLOT_H

/* One CPU kart's shared state (g_aiItemSlots[8]): where the AI put it, and
 * the item it was handed / uses on whom. The VS host copies it into the
 * ring buffer (CommCpuSlot) and the clients copy it back. */
typedef struct AIItemSlot AIItemSlot;
struct AIItemSlot {
    /* 0x000 */ float pos[3];
    /* 0x00C */ float speed;
    /* 0x010 */ float accel;
    /* 0x014 */ int grantedItem;
    /* 0x018 */ int itemTarget;
    /* 0x01C */ int itemUse;
};

#endif /* GAME_TYPES_AIITEMSLOT_H */
