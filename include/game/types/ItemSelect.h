#ifndef GAME_TYPES_ITEMSELECT_H
#define GAME_TYPES_ITEMSELECT_H

/* A kart's item roulette (0x88 bytes; ItemSelect.cpp has its members, the
 * race scenes create it). Its slots are three or five by the item choice
 * mode; an item given directly goes to ITEMSLOT_GIVEN. */
enum { ITEMSLOT_GIVEN = 3 };
struct KartDriver;
struct ItemSlot { int itemId; int uses; };
/* ItemSelect::usesLeft during a spin: set from the item once the roulette
 * stops. */
#define ITEMSELECT_USES_PENDING (-2)
struct clCarObject;
struct ItemSelect {
    int kart;                 /* 0x00 the kart's start slot */
    ItemSlot slots[10];       /* 0x04 */
    int slot, lastSlot, result; /* 0x54 */
    unsigned char spinning;   /* 0x60 */
    unsigned char stopSoundDue; /* 0x61: the item that comes up next plays the stop sound */
    unsigned char pad62[2];
    int timer;                /* 0x64 */
    int unused68;             /* 0x68: 0 in the constructor; nothing reads it */
    int usesLeft;             /* 0x6C uses of the held item (1, or 3 for a triple); ITEMSELECT_USES_PENDING while it spins */
    int queuedItem;           /* 0x70 */
    int unused74;             /* 0x74: 0 in the constructor; nothing reads it */
    struct ItemSelectChildSprite *hud; /* 0x78 */
    unsigned char isPlayer, pad7d[3]; /* 0x7C: the player's roulette (sound, button lights) */
    int blinkFrames;          /* 0x80: frames the display and lights still blink after an item is used or cancelled */
    unsigned char visible;    /* 0x84: blink phase of the display and lights */
    ItemSelect(int kart, int player);
    ~ItemSelect();
    unsigned char CancelItem(KartDriver *kart);
    unsigned char GiveItemOrQueueDrop(KartDriver *kart, int item, unsigned char queue);
    int StartRouletteSpin(KartDriver *kart, int unused, int hostSlot);
    int GetSlotItemId(int idx);
    int AddSlotItem(int itemId, int uses = 1);
    void Reset(unsigned char newValue);
    void StopBlinking();
    unsigned char IsBusy(KartDriver *kart);
    void GiveItem(struct clCarObject *car, int item);
    void RollSlot();
    void DrawHud();
    void ProcessPickup(struct clCarObject *car, int unused, unsigned int buttons, unsigned char active, float value);
    void TickBlink();
    void StopSpin(unsigned int buttons);
    void PutGivenItem(int item);
    unsigned char UseItem(clCarObject *car, int slot, float value);
};

#endif /* GAME_TYPES_ITEMSELECT_H */
