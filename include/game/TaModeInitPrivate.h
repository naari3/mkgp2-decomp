#ifndef GAME_TA_MODE_INIT_PRIVATE_H
#define GAME_TA_MODE_INIT_PRIVATE_H

#include "sound/SoundChannels.h"
#include "game/Backup.h"
#include "game/PreloadEffectResources.h"
#include "game/PreloadItemResources.h"
#include "game/SpriteHandle.h"
#include "game/CalcSoundDirection.h"
#include "game/CoinSystem.h"
#include "game/DrawEffectPool.h"
#include "game/clLineManager.h"
#include "game/voice/RaceVoice.h"
#include "game/clGameMain.h"
#include "game/LapBanner.h"
#include "game/types/ISESlot.h"
#include "game/car.h"
#include "game/BootDispatcher.h"
#include "game/RaceContext.h"
#include "game/types/clItemBoxManager.h"
#include "game/StrPcbDevice.h"
#include "game/Scene3D.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/RaceParams.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/clShadow.h"
#include "game/types/PathManager.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/FinalLapBanner.h"
#include "game/types/clObjCollChecker.h"
#include "game/types/ItemSelect.h"
#include "game/HudManager.h"
#include "game/types/ItemShowcase.h"
#include "game/types/clGameTimeAttack.h"
#include "sysdolphin/baselib/random.h"
#include "game/clGame.h"
#include "game/TransitionEffect.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/ItemSelectChildSprite.h"

extern "C++" {
}

#define CLGAMEWORLD_VTABLE_ELSEWHERE

extern "C" {

extern int g_raceRandSeed;
extern int g_vsPeerLap;
extern int g_playerKartSlot;
extern HSD_LObj *g_raceLight;
extern PathManager *g_pathManager;
extern unsigned char g_lakituDropOrderIssued;
extern int g_raceEndExitTimer;
extern unsigned char g_rendererActivated;
extern unsigned char g_fullThrottleHoldFlag;
extern unsigned int g_prevFrameTimestampLo;
extern unsigned int g_prevFrameTimestampHi;

struct SpawnRow;
struct KartDriver;

long long OSGetTime(void);
}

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
extern ItemSelectChildSprite *g_taItemIcon;
extern float g_taFinishTime;
extern unsigned long long g_taIdleSince; /* OSTime: when the player last let go of the pedals */
}
#endif
