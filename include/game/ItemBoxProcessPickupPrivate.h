#ifndef GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
#define GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
/* Slot item IDs are at +4+8*i; usage values are at +8+8*i.
 * Slot 3 is also used as the direct-give staging slot. */
typedef struct PickupSlot { int uses; int itemId; } PickupSlot;
typedef struct PickupState {
    PickupSlot slots[10];
    int pad_50;
    int slot, lastSlot, result;
    unsigned char spinning, active, pad62[2];
    int timer, pad_68, state, queuedItem, pad_74;
    void *hud;
    unsigned char playSE, pad7d[3];
    int cooldown;
    unsigned char visible;
} PickupState;
extern int g_gameMode, g_itemChoiceMode;
extern unsigned char g_isCommHost;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern int ItemBox_ProcessPickup_data_803F9D10[39];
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
