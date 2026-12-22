#ifndef GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
#define GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
#include "game/types/ItemSelect.h"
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
