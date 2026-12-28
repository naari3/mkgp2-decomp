#ifndef TAMODE_FRAMEUPDATE_PRIVATE_H
#define TAMODE_FRAMEUPDATE_PRIVATE_H

#include "game/PlayerData.h"
#include "game/CoinSystem.h"
#include "game/ItemObjectManager.h"
#include "game/JyugemuFlag.h"
#include "game/RankLog.h"
#include "game/mapeffect/WeatherSystem.h"

#include "game/clsound/ClSound.h"
#include "game/singleton.h"
#include "game/types/PlayerData.h"
#include "game/types/Vec.h"

#include "game/types/clInputInterface.h"

extern "C" {
extern int g_sceneTransitionTimer;
extern struct clScreenEffect *g_screenEffect;
extern clCarObject *g_carObjects[];
#include "game/RaceClock.h"
extern int g_raceResultCode;
extern RaceSound *g_raceSound;
extern unsigned char g_ezTopUseMenuSystem;

struct InputManager;
#include "game/InputMgr.h"
long long OSGetTime(void);
#include "game/clGame.h"
#include "game/CalcSoundDirection.h"
#include "game/PathManager.h"
void Jyugemu_ReverseFlag_Tick(void *flag);
#include "game/Tachometer.h"
#include "game/TransitionEffect.h"
}

#include "game/singleton/RankLog.h"

#include "game/singleton/ScreenEffect.h"

#include "game/singleton/ItemBoxManager.h"

#include "game/QuantizeInput.h"


extern "C" {
struct TaRecord { int character; const char *name; int score; float time; };
extern Vec g_taCamEye, g_taCamInterest;
extern ItemSelectChildSprite *g_taSound;
extern PathManager *g_taPathManager;
extern clCarObject *g_taGhostCar;
extern clShadow *g_raceCamera;
extern TaGhostFrame *g_taGhostCursor;
extern unsigned long g_taGhostFrameCount;
extern int g_taGhostFrame;
extern int g_taGhostHandle, g_taGhostItemUses, g_taBoostItemsLeft, g_taItemUseCooldown, g_taKartSlot;
extern unsigned char g_taGhostEnabled, g_taFirstFrameDone, g_taAutoAccel;
extern unsigned long long g_taIdleSince; /* OSTime: when the player last let go of the pedals */
extern float g_taFinishTime;
int __ptmf_test(const void *);
#include "game/TaDemoCamera.h"
#include "game/types/mtx_fns.h"
int TaRecord_InsertResult(unsigned short *name, unsigned char e0, unsigned char e1, unsigned char e2, int kart, float time);

void PlayStats_IncTaBestRecord(void);
void TitleStats_CaptureRoundContext(clRankLog *, int, float);
}
#endif
