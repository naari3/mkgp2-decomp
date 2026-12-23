#ifndef GAME_HUDFLOWPRIVATE_H
#define GAME_HUDFLOWPRIVATE_H
#include "game/ItemDisplay.h"

#include "game/clsound/ClSound.h"
#include "game/GameIds.h"
struct HudDeleteView { virtual ~HudDeleteView(); };
#include "game/types/clSceneInterface.h"
struct HudRoot {
    HudRoot(); ~HudRoot();
    void *vptr; int pad_4; void *hostVptr; int pad_C;
    int state; clSceneInterface *child;
};
struct HudEnterView {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void Enter(int);
};
#include "game/types/RoundResult.h"
#include "game/types/clGameOver.h"
extern "C" {
extern int g_cupId, g_roundIndex;
extern unsigned char g_raceEnded, g_continueChosen;
#include "game/types/FlashFx.h"

clSceneInterface *clCSSceneAccolade_Create(); clSceneInterface *clCSSceneGetTitle_Create(); clSceneInterface *clCSSceneCoinMilage_Create(); clSceneInterface *clCSSceneGetRace_Create(); clSceneInterface *clRsContinueGP_Create(); clSceneInterface *clCSSceneEnding_Create(int);
void SetTableVariant(int); unsigned char has_title_changed();
void MemoryManager_TimedFree(void *);
}
/* The result screens' music: the system-select stream, started at its
 * configured volume, unless it is already playing. */
static inline void ResultBgm_Play() {
    ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
    clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
}
static inline void ResultBgm_Ensure() {
    if (!clStream_IsPlaying(BGM_SYS_SLT)) ResultBgm_Play();
}

#endif

