#ifndef GAME_TYPES_ITEMSELECTVIEW_H
#define GAME_TYPES_ITEMSELECTVIEW_H

/* The data of an ItemSelect (a kart's item roulette, 0x88 bytes). The C++
 * class is include/game/types/ItemSelect.h; this is its layout for code
 * that reads the members. */
typedef struct ItemSelectView {
    unsigned char pad00[0x1c];
    int itemId;            /* 0x1C */
    int hasItem;           /* 0x20 */
    unsigned char pad24[0x30];
    int slot;              /* 0x54 */
    int lastSlot;          /* 0x58 */
    int result;            /* 0x5C */
    unsigned char spinning; /* 0x60 */
    unsigned char active;  /* 0x61 */
    unsigned char pad62[0x2];
    int timer;             /* 0x64 */
    unsigned char pad68[0x4];
    int state;             /* 0x6C */
    int queuedItem;        /* 0x70 */
    unsigned char pad74[0x4];
    void *hud;             /* 0x78 */
    unsigned char playSE;  /* 0x7C */
    unsigned char pad7d[0x3];
    int cooldown;          /* 0x80 */
    unsigned char dropped; /* 0x84 */
    unsigned char pad85[0x3];
} ItemSelectView;

#endif /* GAME_TYPES_ITEMSELECTVIEW_H */
