#ifndef GAME_TYPES_ITEMSELECT_H
#define GAME_TYPES_ITEMSELECT_H

/* A kart's item roulette (0x88 bytes;
 * ItemSelect.c has its members, the race scenes create it). Slot 3 is also the direct-give staging
 * slot: the given item goes to slots[3].itemId and slots[4].uses is set. */
typedef struct ItemSlot { int uses; int itemId; } ItemSlot;
typedef struct ItemSelect {
    ItemSlot slots[10];       /* 0x00; slots[0].uses holds the constructor's first argument */
    int pad_50;
    int slot, lastSlot, result; /* 0x54 */
    unsigned char spinning, active, pad62[2]; /* 0x60 */
    int timer, pad_68, state, queuedItem, pad_74; /* 0x64 */
    void *hud;                /* 0x78: ItemSelectChildSprite */
    unsigned char playSE, pad7d[3]; /* 0x7C: the player's roulette (sound, button lights) */
    int cooldown;             /* 0x80 */
    unsigned char visible;    /* 0x84: blink phase of the lights; set when a drop is cancelled */
#ifdef __cplusplus
    ItemSelect(int slot, int flag);
#endif
} ItemSelect;

#endif /* GAME_TYPES_ITEMSELECT_H */
