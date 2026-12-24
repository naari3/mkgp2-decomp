#ifndef GAME_ITEMBOXPROCESSPICKUPPRIVATE_H
#define GAME_ITEMBOXPROCESSPICKUPPRIVATE_H

#include "game/mapeffect/WeatherSystem.h"
#include "game/StrPcbDevice.h"
#include "game/types/ItemSelect.h"
extern int g_gameMode, g_itemChoiceMode;
extern unsigned char g_isCommHost;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern int g_multiItemByCount[13][3];
extern int KartMovement_GetCurrentItemId(struct KartDriver *kart);
extern unsigned char KartMovement_EquipItem(struct KartDriver *, int);
extern unsigned char Input_IsItemButtonPressed(int buttons);
#endif
