#ifndef GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
#define GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
/* A kart's item roulette (0x88 bytes; the C++ view for `new` is
 * include/game/types/ItemSelect.h). Slot 3 is also the direct-give staging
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
} ItemSelect;
extern int g_gameMode, g_itemChoiceMode;
extern unsigned char g_isCommHost;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern int g_multiItemByCount[39];
extern void *CarObject_GetRenderObj(void *);
extern int KartMovement_GetCurrentItemId(void *);
extern unsigned char KartMovement_EquipItem(void *, int);
extern unsigned char KartItem_GetCarObjectState_2bc(void *);
extern unsigned char Input_IsItemButtonPressed(void *);
extern unsigned char ItemUse_Gateway(void *, int, float);
extern void *StrPcb_GetInstance(void);
extern void StrPcb_ClearStatusBits(void *, int);
extern void StrPcb_SetStatusBits(void *, int, int);
extern void ItemSelectChildSprite_Update(void *, int);
extern void ItemSelectChildSprite_OnItemDecided(void *);
extern void ItemSelectChildSprite_SetItem(void *, int, int);
extern void KartItem_PlaySE_0x09(void *);
extern void SoundMgr_Stop(int);
extern void SoundMgr_PlaySE(int);
#endif
