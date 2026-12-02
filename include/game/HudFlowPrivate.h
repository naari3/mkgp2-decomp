#ifndef GAME_HUDFLOWPRIVATE_H
#define GAME_HUDFLOWPRIVATE_H
struct HudDeleteView { virtual ~HudDeleteView(); };
struct HudChild { virtual void Destroy(); virtual void Stop(); };
struct HudRoot {
    HudRoot(); ~HudRoot();
    void *vptr; int pad_4; void *hostVptr; int pad_C;
    int state; HudChild *child;
};
struct HudFlow : HudRoot { HudFlow(); };
struct HudEnterView {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void Enter(int);
};
struct HudConfig { unsigned char mode; char pad1[11]; unsigned char flag; char padD[3]; int index; };
struct HudSmall { char opaque[0x18]; HudSmall(); };
extern "C" {
extern void *__vt__14clResultType00[];
extern int g_cupId, g_roundIndex;
extern unsigned char g_raceEnded, lbl_806D17F0;
extern void *lbl_806D1A60;
HudConfig *RoundResult_GetInstance();
void RoundResult_UpdateShowResult(HudConfig *);
void RoundResult_Destroy();
unsigned char clStream_IsPlaying(int);
void clStream_stop(int);
void ClSound_PlayBgmStream(int,int);
int fn_801932F8();
void clStream_setVolume(int,int);
void FlashFx_FadeOut(void *); void FlashFx_Show(void *); void FlashFx_Hide(void *); void FlashFx_Restart(void *);
void *ItemDisplay_GetOrCreate(); void ItemDisplay_Stop(void *);
HudChild *clCSSceneAccolade_Create(); HudChild *clCSSceneGetTitle_Create(); HudChild *clCSSceneCoinMilage_Create(); HudChild *clCSSceneGetRace_Create(); HudChild *clRsContinueGP_Create(); HudChild *clCSSceneEnding_Create(int);
void fn_801DC870(int); unsigned char has_title_changed();
void MemoryManager_TimedFree(void *);
void __dt__17clResultInterfaceFv(HudRoot *, int);
}
#endif

