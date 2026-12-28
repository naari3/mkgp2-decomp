#ifndef GAME_CLCSSCENEPLAYDEMOPRIVATE_H
#define GAME_CLCSSCENEPLAYDEMOPRIVATE_H

#include "game/Debug.h"
#include "game/PreloadItemResources.h"
#include "game/CalcSoundDirection.h"
#include "game/CoinSystem.h"
#include "game/SpriteHandle.h"
#include "game/DVDLoad.h"
#include "sysdolphin/baselib/fobj.h"
#include "game/clLineManager.h"
#include "game/PreloadEffectResources.h"

/* Declarations for clCSScenePlayDemo.cpp (the attract-mode demo race scene
 * and its DemoRace): the race globals and functions the unit uses. */
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/clGameMain.h"
#include "game/clEnemyParam.h"
#include "game/RaceContext.h"
#include "game/Scene3D.h"
#include "game/clItemBoxManager.h"
#include "game/LapBanner.h"

#include "game/RaceSound.h"

#include "game/clsound/ClSound.h"

#include "game/DemoKartScene.h"
#include "game/types/clItemBoxManager.h"

extern "C" {
extern class clCarObject *g_carObjects[4];
extern struct ItemSelect *g_itemSelects[4];
#include "game/types/teSingleton.h"
class clScreenEffect;
#include "game/RaceClock.h"
#include "game/TransitionEffect.h"
#include "game/ItemSelect.h"
#include "sysdolphin/baselib/lobj.h"
}

class clItemBoxManager;

#include "game/types/PathCursor.h"

extern "C" {
extern int g_battleRouletteCounter, g_raceResultCode;
extern const float g_attractFadeFrames;
extern const Vec demoZero1, demoZero2;
extern Vec g_playDemoEye, g_playDemoInterest;
#include "game/clGame.h"
struct KartDriver;
#include "game/car.h"
#include "game/ThinkBoxCreate.h"
#include "game/PathManager.h"
#include "game/types/ISESlot.h"

}
struct HSD_LObj;
#include "game/types/CourseEnvironment.h"
#include "game/types/PathManager.h"
#include "game/types/clCamera.h"
#include "game/types/LakituStart.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/FinalLapBanner.h"
#include "game/types/clObjCollChecker.h"
#include "game/types/AISystem.h"
#include "game/types/ItemSelect.h"
#include "game/types/DVDFileInfo.h"
struct DemoEntry { int character, cup, round, variant, reverse; const char *file; };
#include "game/types/DemoRaceLimits.h"
extern "C" {
extern unsigned long *HSD_RandSeedPtr;
extern unsigned char g_roundItemChoices[3], g_isCommHost;
extern int __OSCurrHeap, g_itemChoiceMode, g_spawnedKartCount, g_vsPeerLap, g_kartStartSlot, g_sceneTransitionTimer;
extern DemoRaceLimits DEMO[8][6];
void EnemyItemDegu_ResetItemCycle();
#include "game/Rand.h"
void srand(unsigned int seed);
#include "game/types/operator_new.h"
void *memset(void *, int, size_t);
void *memcpy(void *, const void *, size_t);
int DVDOpen(const char *, DVDFileInfo *);
void *OSAllocFromHeap(int heap, unsigned long size);
int DVDReadPrio(DVDFileInfo *, void *, int, int, int);
void OSFreeToHeap(int, void *);
void DVDClose(DVDFileInfo *);
void RaceScene_ClearPlayerSlotPointers();
struct SpawnRow;
struct Waypoint *CourseData_GetDefaultPathKey_Safe();

}
#endif /* GAME_CLCSSCENEPLAYDEMOPRIVATE_H */
