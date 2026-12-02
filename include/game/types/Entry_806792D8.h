#ifndef GAME_TYPES_ENTRY_806792D8_H
#define GAME_TYPES_ENTRY_806792D8_H

/* One CPU kart's shared state (lbl_806792D8[8]): where the AI put it, and
 * the item it was handed / uses on whom. The VS host copies it into the
 * ring buffer (CommCpuSlot) and the clients copy it back. */
typedef struct Entry_806792D8 Entry_806792D8;
struct Entry_806792D8 {
    /* 0x000 */ float pos[3];
    /* 0x00C */ float speed;
    /* 0x010 */ float accel;
    /* 0x014 */ int grantedItem;
    /* 0x018 */ int itemTarget;
    /* 0x01C */ int itemUse;
};

#endif /* GAME_TYPES_ENTRY_806792D8_H */
