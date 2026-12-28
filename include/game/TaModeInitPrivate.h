#ifndef GAME_TA_MODE_INIT_PRIVATE_H
#define GAME_TA_MODE_INIT_PRIVATE_H

#include "game/Debug.h"
#include "game/PreloadEffectResources.h"
#include "game/PreloadItemResources.h"
#include "game/SpriteHandle.h"
#include "game/CalcSoundDirection.h"
#include "game/CoinSystem.h"
#include "game/DrawEffectPool.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTables.h"
#include "game/OSAlloc_Game.h"
#include "game/PlayStats.h"
#include "game/SceneDrawList.h"
#include "game/clLineManager.h"
#include "game/clRom.h"

#include "game/voice/RaceVoice.h"
#include "game/clGameMain.h"
#include "game/clEnemyParam.h"
#include "game/LakituStart.h"
#include "game/LapBanner.h"
#include "game/ISESlot.h"
#include "game/CObjLineBuffer.h"
#include "game/car.h"
#include "game/BootDispatcher.h"
#include "game/ItemEffectBus.h"
#include "game/RaceContext.h"
#include "game/clItemBoxManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/StrPcbDevice.h"
#include "game/Scene3D.h"
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}
#include "game/types/RaceParams.h"

#define CLGAMEWORLD_VTABLE_ELSEWHERE
#include "game/types/clGameWorld.h"

#include "game/types/CourseEnvironment.h"

#include "game/types/clShadow.h"
#include "game/types/Vec.h"


#include "game/types/PathManager.h"

#include "game/types/LakituStart.h"

#include "game/types/clCamera.h"

#include "game/types/JyugemuFlag.h"

#include "game/types/JyugemuReverseFlag.h"

#include "game/types/FinalLapBanner.h"

#include "game/types/clObjCollChecker.h"

#include "game/types/ItemSelect.h"

#include "game/types/RaceSound.h"

#include "game/HudManager.h"

#include "game/types/ItemShowcase.h"

#include "game/types/clGameTimeAttack.h"

extern "C" {
extern const float lbl_806D47DC;
extern const float lbl_806D47E0;
extern const float lbl_806D47EC;
extern const float lbl_806D47F4;

#include "sysdolphin/baselib/random.h"
extern int g_raceRandSeed;
extern int g_frameCounter;
extern int g_vsPeerLap;
extern int g_playerKartSlot;
extern void *g_raceRenderTarget;
extern class clCarObject *g_carObjects[4];
extern ItemSelect *g_itemSelects[4];
extern PathManager *g_pathManager;
extern unsigned char g_lakituDropOrderIssued;
extern clObjCollChecker *g_objCollChecker;
extern int g_sceneTransitionTimer;
extern int g_raceEndExitTimer;
extern unsigned char g_rendererActivated;
#include "game/RaceClock.h"
extern int g_raceResultCode;
extern RaceSound *g_raceSound;
extern int g_battleRouletteCounter;
extern unsigned char g_fullThrottleHoldFlag;
extern unsigned int g_prevFrameTimestampLo;
extern unsigned int g_prevFrameTimestampHi;
extern PathManager *g_raceRankingPathObject;

#include "game/clGame.h"
#include "game/TransitionEffect.h"
void ClRomTable_ClearPaths(void);
#include "sysdolphin/baselib/lobj.h"
struct SpawnRow;
struct KartDriver;


#include "game/Tachometer.h"
#include "game/HitMessageOverlay.h"
long long OSGetTime(void);
#include "game/CardReward.h"
}

#include "game/ItemSelectChildSprite.h"
struct TaGhostSource { int character; const char *file; unsigned long size; int unused; };
extern "C" {
extern int g_taRandSeed, g_taKartSlot, g_taGhostFrame, g_taGhostHandle, g_taGhostItemUses, g_taBoostItemsLeft, g_taItemUseCooldown;
extern unsigned char g_taGhostEnabled, g_taFirstFrameDone, g_taAutoAccel;
extern class clCarObject *g_taGhostCar;
extern PathManager *g_taPathManager;
extern void *g_taGhostFileData;
extern struct TaGhostFrame *g_taGhostCursor;
extern HSD_LObj *g_taShadowLight;
extern unsigned long g_taGhostFrameCount;
extern ItemSelectChildSprite *g_taSound;
extern float g_taFinishTime;
extern unsigned long long g_taIdleSince; /* OSTime: when the player last let go of the pedals */
void PlayStats_IncTaPlay();
}
#endif
