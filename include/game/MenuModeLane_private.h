#ifndef MENU_MODE_LANE_PRIVATE_H
#define MENU_MODE_LANE_PRIVATE_H
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/InputJumpMode.h"
extern "C++" {
void *operator new(size_t);
void operator delete(void *) throw();
}
#include "game/types/MenuMode.h"
extern "C" {
extern int g_cupId, g_localPcbRole, g_gameMode, g_roundIndex;
extern enum CharacterId g_characterId;
extern enum CcClass g_ccClass;
extern int g_kartVariant, g_raceRewardItem;
extern unsigned char g_raceTimerOn, g_lakituStartAnimDone, g_namCamFlag;
extern unsigned char g_ezTopFirstCreate, g_ezTopUseMenuSystem, g_autoAccelerate;
extern char __RTTI__16clEzTopInterface[8], clSceneInterface_RTTI_806D0054[8];
extern void *__vt__14clEzTopForText[], *__vt__16clEzTopInterface[], *__vt__16clSceneInterface[], *__vt__7clEzTop[];
void JobRunner_Destroy(); void CupRoundTable_Destroy();
void CupRoundTable_GetInstance(); void JobRunner_GetInstance();
void SpriteHandle_ResetAll(); void clRom_PurgeAll();
#include "game/MemoryManager_Alloc.h"
void __dt__11clJobRunnerFv(void *, int);
}
#endif
