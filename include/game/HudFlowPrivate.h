#ifndef GAME_HUDFLOWPRIVATE_H
#define GAME_HUDFLOWPRIVATE_H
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
extern void *g_flashFx;
unsigned char clStream_IsPlaying(int);
void clStream_stop(int);
void ClSound_PlayBgmStream(int,int);
int ClSound_GetBgmVolume();
void clStream_setVolume(int,int);
void FlashFx_FadeOut(void *); void FlashFx_Show(void *); void FlashFx_Hide(void *); void FlashFx_Restart(void *);
void *ItemDisplay_GetOrCreate(); void ItemDisplay_Stop(void *);
clSceneInterface *clCSSceneAccolade_Create(); clSceneInterface *clCSSceneGetTitle_Create(); clSceneInterface *clCSSceneCoinMilage_Create(); clSceneInterface *clCSSceneGetRace_Create(); clSceneInterface *clRsContinueGP_Create(); clSceneInterface *clCSSceneEnding_Create(int);
void SetTableVariant(int); unsigned char has_title_changed();
void MemoryManager_TimedFree(void *);
}
#endif

