#ifndef TAMODE_FRAMEUPDATE_PRIVATE_H
#define TAMODE_FRAMEUPDATE_PRIVATE_H

#include "game/clGameMain.h"
#include "game/clEzTop.h"
#include "game/PlayStats.h"
#include "game/PlayerData.h"
#include "game/CoinSystem.h"
#include "game/ItemObjectManager.h"
#include "game/JyugemuFlag.h"
#include "game/RankLog.h"
#include "game/RaceSound.h"
#include "game/clsound/ClSound.h"
#include "game/singleton.h"
#include "game/types/PlayerData.h"
#include "game/types/Vec.h"
#include "game/types/clInputInterface.h"
#include "game/types/teSingleton.h"
#include "game/RaceClock.h"
#include "game/InputMgr.h"
#include "game/clGame.h"
#include "game/CalcSoundDirection.h"
#include "game/PathManager.h"
#include "game/Tachometer.h"
#include "game/TransitionEffect.h"
#include "game/QuantizeInput.h"
#include "game/TaDemoCamera.h"
#include "game/types/mtx_fns.h"
#include "game/TaModeInitPrivate.h"

extern "C" {
class clScreenEffect;

struct InputManager;
long long OSGetTime(void);
}

class clRankLog;

class clItemBoxManager;

extern "C" {
struct TaRecord { int character; const char *name; int score; float time; };
extern Vec g_taCamEye, g_taCamInterest;
extern ItemSelectChildSprite *g_taItemIcon;
extern PathManager *g_taPathManager;
extern clCarObject *g_taGhostCar;
extern TaGhostFrame *g_taGhostCursor;
extern unsigned long g_taGhostFrameCount;
extern int g_taGhostFrame;
extern int g_taGhostHandle, g_taGhostItemUses, g_taBoostItemsLeft, g_taItemUseCooldown, g_taKartSlot;
extern unsigned char g_taGhostEnabled, g_taFirstFrameDone, g_taAutoAccel;
extern unsigned long long g_taIdleSince; /* OSTime: when the player last let go of the pedals */
extern float g_taFinishTime;
int __ptmf_test(const void *);
int TaRecord_InsertResult(unsigned short *name, unsigned char title, unsigned char titleParam, unsigned char titleName, int kart, float time);

}
#endif
