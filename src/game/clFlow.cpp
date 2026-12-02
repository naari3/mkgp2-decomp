/*
 * 0x801B7B04..0x801BA1A4: clFlow, the menu flow, and clFlowProcess, the base
 * of the menu steps. One TU (the data puts the course tables, clFlow's table,
 * the jump tables and clFlowProcess's table in that order). -inline deferred,
 * so the functions are in reverse address order. The middle is the old
 * FlowTimer_UpdateDigits.c patchwork (tools/merge_tus.py; names suffixed _pN, mapped back
 * in tools/extab_user_renames.json); the clFlow members still read the object
 * through their part's view type.
 */
#include "game/types/c_region.h"
#include "game/types/PlayerData.h"
C_REGION_BEGIN
/* 18 TUs merged by tools/merge_tus.py, .text 0x801b7ef8..0x801ba034.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== .bss pool: countdown sprites, used through the section anchor by FlowTimer_UpdateDigits and __ct__6clFlowFv ==== */
/* defined in C++ mode: a C++ TU lays .bss out in definition order, a C TU in first-use order */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
#include "game/types/Sprite.h"
extern "C" {
Sprite *g_flowTimerDigitSprites[3];
Sprite *g_flowTimerRingSprites[4];
short *g_flowTimerDigitParams[5];
}
#pragma cplusplus reset
C_REGION_BEGIN


#pragma cplusplus off
/* .sdata: reset to -1 when the flow ends (clFlow::~clFlow). */
int g_flowBannerState = -1;
#include "game/types/CupCourseEntry.h"
#include "game/types/CourseSelectEntry.h"
CupCourseEntry GetCourseSelectEntry_data_8049A248[9][8] = {
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, { 1, 0, 1 }, { 0, 0, 0 }, { 1, 0, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 2, 0 }, { 0, 0, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, { 1, 0, 1 }, { 0, 0, 0 }, { 1, 0, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 2, 1 }, { 1, 2, 1 }, { 0, 3, 0 }, { 1, 3, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
};

CourseSelectEntry GetCourseSelectEntry_data_8049A5A8[16] = {
    { 7, 0, 0, 0x1B4F, 0x1B4F, 0x1729 },
    { 7, 1, 0, 0x1B4F, 0x1B4F, 0x1729 },
    { 1, 0, 0, 0x1B4F, 0x1B4F, 0x172A },
    { 1, 1, 0, 0x1B4F, 0x1B4F, 0x172A },
    { 8, 0, 0, 0x1B4F, 0x1B4F, 0x172B },
    { 8, 1, 0, 0x1B4F, 0x1B4F, 0x172B },
    { 2, 0, 0, 0x1B4F, 0x1B4F, 0x172C },
    { 2, 1, 0, 0x1B4F, 0x1B4F, 0x172C },
    { 3, 0, 0, 0x1B4F, 0x1B4F, 0x172D },
    { 3, 1, 0, 0x1B4F, 0x1B4F, 0x172D },
    { 4, 0, 0, 0x1B4F, 0x1B4F, 0x172E },
    { 4, 1, 0, 0x1B4F, 0x1B4F, 0x172E },
    { 5, 0, 0, 0x1B4F, 0x1B4F, 0x172F },
    { 5, 1, 0, 0x1B4F, 0x1B4F, 0x172F },
    { 6, 0, 0, 0x1B4F, 0x1B4F, 0x1730 },
    { 6, 1, 0, 0x1B4F, 0x1B4F, 0x1730 }
};
#pragma cplusplus reset


#pragma cplusplus on
#include "game/types/clJobRunner.h"
#define CLFLOWPROCESS_PURE
#include "game/types/clFlowProcess.h"
/* The menu flow: owns the current menu scene (child) and the countdown,
 * coin and fade sprites shared by the menu screens. */
struct MenuChildView;
class clFlow : public clJobRunner {
public:
    clFlow();
    virtual int Update();
    virtual void Draw();
    virtual ~clFlow();
    unsigned char finished;
    MenuChildView *child;
};
#pragma cplusplus reset


#pragma cplusplus on
clFlowProcess::clFlowProcess() {}
clFlowProcess::~clFlowProcess() {}
extern "C" clFlow *clFlow_Create(void) {
    return new clFlow;
}
#pragma cplusplus reset

#pragma exceptions off
#pragma cplusplus off
#include "game/types/CourseSelectEntry.h"

#include "game/types/CupCourseEntry.h"

extern CourseSelectEntry GetCourseSelectEntry_data_8049A5A8[];
extern CupCourseEntry GetCourseSelectEntry_data_8049A248[][8];
extern int g_roundIndex;
extern int g_cupId;

CupCourseEntry *CupCourse_GetRoundEntry(int round) {
    int cup;

    if (round == -1) {
        round = g_roundIndex;
    }
    if (g_cupId == 7) {
        cup = 0;
    } else if (g_cupId == 1) {
        cup = 1;
    } else if (g_cupId == 8) {
        cup = 2;
    } else if (g_cupId == 2) {
        cup = 3;
    } else if (g_cupId == 3) {
        cup = 4;
    } else if (g_cupId == 4) {
        cup = 5;
    } else if (g_cupId == 5) {
        cup = 6;
    } else if (g_cupId == 6) {
        cup = 7;
    } else {
        cup = 0;
    }
    return &GetCourseSelectEntry_data_8049A248[cup][round];
}

CourseSelectEntry *GetCourseSelectEntry(int idx) {
    if (idx < 0) {
        idx = 0;
    }
    if (idx > 15) {
        idx = 15;
    }
    return &GetCourseSelectEntry_data_8049A5A8[idx];
}


#pragma cplusplus reset
#pragma exceptions reset

/* ==== game/fn_801B9928.cpp (0x801b9928) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *) throw();
struct SceneBase {
virtual ~SceneBase() {}
virtual void Destroy();
virtual void Update();
virtual void Draw();
bool done;
SceneBase() : done(false) {}
};
struct MenuModeBase : SceneBase {
virtual void _key();
int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
int role, modeFlag, items[3], character, kart, mode, roundIndex, cc, gate;
int jumpMode;
int selection;
MenuModeBase();
~MenuModeBase();
};
struct MenuWidget {
char pad[0x3c]; float x, y;
MenuWidget(int);
void SetPosition(float a, float b) { x=a; y=b; }
};
struct MenuScene : MenuModeBase {
virtual void _key();
~MenuScene();
int state, state2;
MenuWidget *widgets[3];
MenuScene();
};
struct GameModeBase {
void *vt;
GameModeBase();
~GameModeBase();
};
struct MenuDisplay {
char opaque[0x1c];
MenuDisplay(int);
};
struct MenuMode : GameModeBase {
MenuMode();
MenuModeBase *scene;
int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
int role, modeFlag, character, kart, menuId, mode, roundIndex, gate, selection;
MenuDisplay *display;
};
extern "C"{
extern int g_cupId, g_localPcbRole, g_characterId, g_gameMode, g_roundIndex;
extern int g_ccClass, g_kartVariant, g_humanPlayerCount;
extern unsigned char g_rendererGateFlag, g_lakituStartAnimDone, g_namCamFlag;
extern unsigned char lbl_806D0050, lbl_806D0051, lbl_806D1290;
extern unsigned char g_roundItemChoices[3];
extern int lbl_806CF110;
extern volatile int lbl_806D12C0;
extern int lbl_804E53B0[3];
extern char __RTTI__16clEzTopInterface[8], lbl_806D0054[8];
extern PlayerData g_playerData;
extern void *lbl_804E5444[], *lbl_804E549C[], *__vt__16clSceneInterface[], *lbl_804E54D8[];
extern const float lbl_806DA690, lbl_806DA694, lbl_806DA698, lbl_806DA69C;
void fn_8023E808(MenuWidget *, int);
void JobRunner_Destroy(); void CupRoundTable_Destroy();
void fn_801F6494(); int GetTableVariant();
SceneBase *clMnSystem_Create();
MenuModeBase *__dynamic_cast(SceneBase *, int, char *, char *, int);
void CupRoundTable_GetInstance(); void JobRunner_GetInstance();
void CreditHud_Draw(MenuDisplay *); void CreditHud_Update(MenuDisplay *);
void CreditHud_dtor(MenuDisplay *, int);
void SetTimerModeEnabled(int); void SetCourseParams(int,int,int,int);
int VSMode_SeedRandomItemSequence(int,int,int);
int GetDisplayBufferIndex();
int RaceSlot_InitSlot(int, int, int, int, int);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
void SetKartVariant(int); void fn_801DC870(int);
void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void MemoryManager_TimedFree(void *);
void __dt__11clJobRunnerFv(void *, int);
}
#include "game/FlowScene.h"
struct MenuChildView {
virtual ~MenuChildView();
virtual int Update();
virtual void Draw();
};
struct MenuEntryScene : MenuChildView { char state[0x14 - 4]; MenuEntryScene(); };
struct MenuTitleScene : MenuChildView { char state[0x20 - 4]; MenuTitleScene(); };
struct MenuAttractScene : MenuChildView { char state[0x38 - 4]; MenuAttractScene(); };
struct clFlowEntryBT : MenuChildView { char state[0x28 - 4]; clFlowEntryBT(); };
struct clFlowFigureBT : MenuChildView { char state[0x38 - 4]; clFlowFigureBT(); };
struct MenuCardScene : MenuChildView { char state[0x2c - 4]; MenuCardScene(); };
struct MenuClassScene : MenuChildView { char state[0x58 - 4]; MenuClassScene(); };
struct MenuFrameSelectionScene : MenuChildView { char state[0x1d8 - 4]; MenuFrameSelectionScene(); };
struct MenuKartScene : MenuChildView { char state[0xdc - 4]; MenuKartScene(); };
struct MenuFigureScene : MenuChildView { char state[0xb0 - 4]; MenuFigureScene(); };
struct MenuCupScene : MenuChildView { char state[0x158 - 4]; MenuCupScene(); };
struct MenuRoundScene : MenuChildView { char state[0x16c - 4]; MenuRoundScene(); };
struct MenuCourseScene : MenuChildView { char state[0x160 - 4]; MenuCourseScene(); };
struct MenuItemSelectScene : MenuChildView { char state[0xec - 4]; MenuItemSelectScene(); };
struct MenuItemScene : MenuChildView { char state[0x34 - 4]; MenuItemScene(); };
struct MenuGpPleaseScene : MenuChildView { char state[0x1c - 4]; MenuGpPleaseScene(); };
struct MenuTaPleaseScene : MenuChildView { char state[0x3c - 4]; MenuTaPleaseScene(); };
struct Menuranking_displayScene : MenuChildView { char state[0x3c - 4]; Menuranking_displayScene(); };

extern "C"{
extern "C" { extern Sprite *g_flowTimerDigitSprites[3]; extern Sprite *g_flowTimerRingSprites[4]; extern short *g_flowTimerDigitParams[5]; }
extern void *__vt__6clFlow[];
extern unsigned char lbl_806D17F0, lbl_806D17F1, lbl_806D17F2, g_flowActive, g_flowBgmStarted;
extern int g_flowBannerState, g_flowGuideMsgId, g_flowGuideState, g_flowCaptionTimer;
extern Sprite *g_flowBgSprite, *g_flowBannerSprite, *g_flowGuideSprite, *g_flowCaptionSprite;
extern unsigned char g_flowCaptionAlt, g_screenFadeIn, g_screenFadeOut;
extern signed char g_screenFadeLevel;
extern signed char g_flowCaptionState;
extern Sprite *g_flowCoinSprite;
extern float g_screenFadeY, g_flowHintAlpha;
extern signed char g_flowHintVariant;
extern signed char g_flowHintFade;
extern Sprite *g_flowHintSpriteA, *g_flowHintSpriteB;
extern const float lbl_806D9890, lbl_806D98B8, lbl_806D98E0, lbl_806D9948, lbl_806D994C, lbl_806D9950;
extern const float lbl_806D9954, lbl_806D9958, lbl_806D995C, lbl_806D991C;
void fn_8002CFB8(int,int,int,int);
void PcbLink_Destroy(); void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void ProcessSystemTick(int); void PcbSlot_ResetScratchAreas(); void CommBroadcast_ClearTable(); void SyncSlot_Reset();
void PreloadResource(int); int FlowTimer_Set(float);
short *SpriteAnim_FindParam(Sprite *, short);
void *StrPcb_GetInstance(); void StrPcb_ForceRun_Neutral(void *); void StrPcb_ResetCommands_Neutral(void *, int);
int CountPeersWithRole(int); void SetLocalPcbRole(int); void SetTimerModeEnabled(int);
unsigned char PlayerData_IsCurrentCupStageCleared(void *);
void FlowCoinDisplay_Show(int);
char *PcbLink_GetInstance_p17();
}
extern "C"void Sprite_CreateWithParams(Sprite *, int, int, float, float, float, float, float, float);
inline Sprite::Sprite(int a, int b, float x, float y) {
float scale = lbl_806D98E0;
float zero = lbl_806D9890;
Sprite_CreateWithParams(this, a, b, x, y, scale, scale, zero, zero);
}
inline void CourseSetFlag(char *flag) { *flag = 1; }
struct CourseInputImpl {
void *vt; unsigned char enabled, flag5, flag6; int fields[8];
};
extern "C"{ extern void *lbl_803FDF28[], *lbl_803FDF40[]; void *Alloc(unsigned long); }
inline void CourseEnsureInput() {
if (((g_pInputState) == 0 ? 0 : (g_pInputState)) == 0) {
CourseInputImpl *p = (CourseInputImpl *)Alloc(0x28);
if (p) {
p->vt = lbl_803FDF28;
g_pInputState = (InputState *)p;
p->vt = lbl_803FDF40;
p->enabled=0; p->flag5=1; p->flag6=1;
p->fields[0]=0; p->fields[1]=0; p->fields[2]=0; p->fields[3]=0;
p->fields[4]=0; p->fields[5]=0; p->fields[6]=0; p->fields[7]=0;
}
}
StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
}
clFlow::clFlow() {
fn_8002CFB8(0,0,0,0);
delete (VObject *)g_pInputState;
g_pInputState=0;
PcbLink_Destroy(); SpriteHandle_ResetAll(); clRom_PurgeAll(); ProcessSystemTick(0);
PcbSlot_ResetScratchAreas(); CommBroadcast_ClearTable(); SyncSlot_Reset();
PreloadResource(0x186E); PreloadResource(0x186F); PreloadResource(0x1870); PreloadResource(0x1871);
PreloadResource(0x1872); PreloadResource(0x1873); PreloadResource(0x1874); PreloadResource(0x1875);
ProcessSystemTick(0);
finished=0; g_flowActive=1; g_flowBgmStarted=0; g_flowBannerState=-1;
g_flowBgSprite=0; g_flowBannerSprite=0; g_flowGuideSprite=0; g_flowGuideMsgId=0;
g_flowGuideState=0; g_flowCaptionSprite=0; g_flowCaptionTimer=0;
g_flowCaptionState=0; g_flowCaptionAlt=0; g_flowCoinSprite=0;
g_screenFadeIn=0; g_screenFadeOut=0; g_screenFadeY=lbl_806D9890; g_screenFadeLevel=0;
FlowTimer_Set(lbl_806D98B8);
g_flowTimerDigitSprites[0]=new Sprite(0xA2,1,0);
g_flowTimerDigitSprites[1]=new Sprite(0xA1,1,0);
g_flowTimerDigitSprites[2]=new Sprite(0xA0,1,0);
g_flowTimerDigitParams[0]=SpriteAnim_FindParam(g_flowTimerDigitSprites[0],0x1842);
g_flowTimerDigitParams[1]=SpriteAnim_FindParam(g_flowTimerDigitSprites[0],0x1843);
g_flowTimerDigitParams[2]=SpriteAnim_FindParam(g_flowTimerDigitSprites[1],0x1842);
g_flowTimerDigitParams[4]=SpriteAnim_FindParam(g_flowTimerDigitSprites[2],0x184C);
g_flowTimerRingSprites[0]=new Sprite(0xA6,1,0);
g_flowTimerRingSprites[1]=new Sprite(0xA5,1,0);
g_flowTimerRingSprites[2]=new Sprite(0xA4,1,0);
g_flowTimerRingSprites[3]=new Sprite(0xA3,1,0);
{int i;
for (i = 0; i < 3; i++) g_flowTimerDigitSprites[i]->SetPos(lbl_806D9948, lbl_806D994C);
for (i = 0; i < 4; i++) g_flowTimerRingSprites[i]->SetPos(lbl_806D9948, lbl_806D9950);
}
g_flowHintSpriteA=new Sprite(0x74,1,lbl_806D9954,lbl_806D9958);
g_flowHintSpriteB=new Sprite(0x4A,1,lbl_806D995C,lbl_806D991C);
g_flowHintAlpha=lbl_806D9890; g_flowHintFade=0; g_flowHintVariant=9;
ProcessSystemTick(0);
if (lbl_806D17F0) {
if (lbl_806D17F1) {
CourseEnsureInput();
if (CountPeersWithRole(-1)==1) { SetLocalPcbRole(0); g_gameMode=0; SetTimerModeEnabled(0); }
child=new MenuClassScene;
} else if (g_gameMode==2) {
CourseEnsureInput(); g_gameMode=0;
child=new MenuClassScene;
} else if (lbl_806D17F2) {
CourseEnsureInput();
if (PlayerData_IsCurrentCupStageCleared(&g_playerData)) child=new MenuCupScene;
else child=new MenuRoundScene;
} else {
CourseEnsureInput(); child=new MenuFrameSelectionScene;
}
} else child=new MenuEntryScene;
lbl_806D17F0=0; lbl_806D17F1=0; lbl_806D17F2=0;
FlowCoinDisplay_Show(0);
CourseSetFlag(PcbLink_GetInstance_p17());
CourseSetFlag(PcbLink_GetInstance_p17()+0x12);
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset
C_REGION_END


/* ==== game/fn_801B9740.cpp (0x801b9740) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
C_REGION_END
#pragma cplusplus on
extern "C"{
extern void *__vt__6clFlow[];
extern unsigned char g_flowBgmStarted;
extern unsigned char g_flowActive;
extern int g_flowBannerState;
extern Sprite *g_flowCoinSprite;
extern Sprite *g_flowBgSprite;
extern Sprite *g_flowBannerSprite;
extern Sprite *g_flowGuideSprite;
extern Sprite *g_flowCaptionSprite;
extern Sprite *g_flowHintSpriteA;
extern Sprite *g_flowHintSpriteB;
extern Sprite *g_flowTimerDigitSprites[3];
extern Sprite *g_flowTimerRingSprites[4];
extern "C" InputState *g_pInputState;
void ReleaseResource(int id);
unsigned char clStream_IsPlaying(int arg);
void clStream_stop(int arg);
void clStream_StopAll(void);
void FlowCoinDisplay_Show(int arg);
void PcbLink_Destroy(void);
void SpriteHandle_ResetAll(void);
void clRom_PurgeAll(void);
}
clFlow::~clFlow() {
ReleaseResource(0x186E);
ReleaseResource(0x186F);
ReleaseResource(0x1870);
ReleaseResource(0x1871);
ReleaseResource(0x1872);
ReleaseResource(0x1873);
ReleaseResource(0x1874);
ReleaseResource(0x1875);
if (g_flowBgmStarted) {
if (clStream_IsPlaying(1)) {
clStream_stop(1);
}
clStream_StopAll();
g_flowBgmStarted = 0;
}
FlowCoinDisplay_Show(-1);
delete g_flowCoinSprite;
delete g_flowBgSprite;
delete g_flowBannerSprite;
delete g_flowGuideSprite;
delete g_flowCaptionSprite;
g_flowCoinSprite = 0;
g_flowBannerState = -1;
g_flowBgSprite = 0;
g_flowBannerSprite = 0;
g_flowGuideSprite = 0;
g_flowCaptionSprite = 0;
g_flowActive = 0;
delete g_flowHintSpriteA;
delete g_flowHintSpriteB;
g_flowHintSpriteA = 0;
g_flowHintSpriteB = 0;
for (int i = 0; i < 3; i++) {
delete g_flowTimerDigitSprites[i];
g_flowTimerDigitSprites[i] = 0;
}
for (int j = 0; j < 4; j++) {
delete g_flowTimerRingSprites[j];
g_flowTimerRingSprites[j] = 0;
}
delete (VObject *)g_pInputState;
g_pInputState = 0;
PcbLink_Destroy();
SpriteHandle_ResetAll();
clRom_PurgeAll();
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/MenuScene_Dispatch.cpp (0x801b8ec0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
#include "game/FlowScene.h"
#include "game/SpritePairOwner.h"
extern "C"{
extern Sprite *g_flowBgSprite, *g_flowBannerSprite, *g_flowGuideSprite, *g_flowCaptionSprite;
extern Sprite *g_flowCoinSprite, *g_flowHintSpriteA, *g_flowHintSpriteB;
extern Sprite *g_flowTimerDigitSprites[3], *g_flowTimerRingSprites[4];
extern unsigned char g_screenFadeIn, g_screenFadeOut;
extern signed char g_flowTimerDigitStyle, g_flowTimerRingStyle;
extern signed char g_flowHintVariant;
extern signed char g_screenFadeLevel;
extern float g_screenFadeY, g_flowHintAlpha;
void SprSlot_Create(int, int, int, int, int);
void SprSlot_SetScale(float, float);
void SprSlot_SetPos(float, float);
void SprSlot_SetColor(float, float, float, float);
void SprSlot_Commit();
void SpriteHandle_DrawAllLayersThunk1();
}
extern "C"{
void CGameCoin_ProcessInput(InputState *);
void SprSlot_ClearAll(); void CardSession_Step(); void *PcbLink_GetInstance(); void StatusOutput_Update(void *);
void GXDrawDone(); void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void Sprite_SetupAnim(struct Sprite *, int, int, int);
void Sprite_SetAnimParam_p15(Sprite *, int, short);
void fn_801A0550(struct Sprite *); void Sprite_Destroy(struct Sprite *, int);
int FlowTimer_UpdateDigits();
int CreditMgr_GetCoinsPerCredit(int);
extern int g_flowBannerState, g_flowGuideMsgId, g_flowGuideState, g_flowCaptionTimer, g_flowCaptionKind, g_flowCoinPlayer;
extern signed char g_flowHintFade;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
extern short g_flowCaptionParam;
extern short *g_flowCoinTensDigit, *g_flowCoinUnitsDigit, *g_flowCostTensDigit, *g_flowCostUnitsDigit;
extern const float lbl_806D9890, lbl_806D98E0, lbl_806D98E8, lbl_806D98EC, lbl_806D98F8, lbl_806D98FC;
extern const float lbl_806D9924, lbl_806D9928, lbl_806D992C, lbl_806D9930, lbl_806D9934;
extern const double lbl_806D9938, lbl_806D9940;
}

#pragma fp_contract off

int clFlow::Update() {
if (finished) return 4;
if (GetInput()) CGameCoin_ProcessInput(GetInput());
SprSlot_ClearAll();
CardSession_Step();
StatusOutput_Update(PcbLink_GetInstance());
int next = -1;
if (child) next = child->Update();
if (next != -1) {
GXDrawDone();
delete child;
child = 0;
SpriteHandle_ResetAll();
clRom_PurgeAll();
switch (next) {
case 2:
child = new MenuEntryScene;
break;
case 7:
child = new MenuTitleScene;
break;
case 6:
child = new MenuAttractScene;
break;
case 49:
child = new clFlowEntryBT;
break;
case 48:
child = new clFlowFigureBT;
break;
case 9:
child = new MenuCardScene;
break;
case 11:
child = new MenuClassScene;
break;
case 13:
child = new MenuFrameSelectionScene;
break;
case 15:
child = new MenuKartScene;
break;
case 19:
child = new MenuFigureScene;
break;
case 21:
child = new MenuCupScene;
break;
case 27:
child = new MenuRoundScene;
break;
case 23:
child = new MenuCourseScene;
break;
case 25:
child = new MenuCourseScene;
break;
case 34:
child = new MenuItemSelectScene;
break;
case 33:
child = new MenuItemScene;
break;
case 37:
child = new MenuGpPleaseScene;
break;
case 38:
child = new MenuTaPleaseScene;
break;
case 39:
child = new Menuranking_displayScene;
break;
case 42: finished = 1; break;
case 0: case 1: default: break;
}
}
if (g_flowBannerState != -1) {
if (g_flowBgSprite) Sprite_AdvanceAnim(g_flowBgSprite, lbl_806D9924);
if (g_flowBannerSprite) {
if (g_flowBannerState == 0) {
if (!Sprite_AdvanceAnim(g_flowBannerSprite, lbl_806D9924)) {
Sprite_SetupAnim(g_flowBannerSprite, 0x4C, 1, 0);
SpriteAnim_SetFlag(g_flowBannerSprite, 1);
++g_flowBannerState;
}
} else if (g_flowBannerState == 1) Sprite_AdvanceAnim(g_flowBannerSprite, lbl_806D9924);
}
}
if (g_flowGuideSprite) {
unsigned char active = Sprite_AdvanceAnim(g_flowGuideSprite, lbl_806D9924);
if (g_flowGuideState == 0 && !active) {
Sprite_SetupAnim(g_flowGuideSprite, 0x1DD, 0, 0);
Sprite_SetAnimParam_p15(g_flowGuideSprite, 0x1AD4, (short)g_flowGuideMsgId);
fn_801A0550(g_flowGuideSprite);
Sprite *sprite = g_flowGuideSprite;
sprite->x = lbl_806D98F8;
sprite->y = lbl_806D98FC;
SpriteAnim_SetFlag(g_flowGuideSprite, 1);
++g_flowGuideState;
}
if (g_flowGuideState == 2 && !active) {
Sprite_Destroy(g_flowGuideSprite, 1);
g_flowGuideSprite = 0;
g_flowGuideState = 0;
}
}
if (g_flowCaptionSprite) {
unsigned char active = Sprite_AdvanceAnim(g_flowCaptionSprite, lbl_806D9924);
if (g_flowCaptionState == 0 && !active) {
if (g_flowCaptionKind == 13) {
Sprite_SetupAnim(g_flowCaptionSprite, 0x167, 1, 0);
Sprite_SetAnimParam_p15(g_flowCaptionSprite, 0x1D3E, g_flowCaptionParam);
}
if (g_flowCaptionKind == 21) {
if (g_flowCaptionAlt) Sprite_SetupAnim(g_flowCaptionSprite, 0x18E, 1, 0);
else Sprite_SetupAnim(g_flowCaptionSprite, 0x184, 1, 0);
}
SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
++g_flowCaptionState;
}
if (g_flowCaptionState == 2) {
++g_flowCaptionTimer;
if (g_flowCaptionKind == 13 && !active) {
Sprite_SetupAnim(g_flowCaptionSprite, 0x150, 1, 0);
Sprite *sprite = g_flowCaptionSprite;
sprite->x = lbl_806D98E8;
sprite->y = lbl_806D9928;
SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
}
if (g_flowCaptionKind == 21) {
int frame = g_flowCaptionTimer;
float scale;
float y;
y = lbl_806D98EC + lbl_806D9930 * (float)frame;
scale = lbl_806D992C * (float)frame;
g_flowCaptionSprite->y = y;
g_flowCaptionSprite->scaleY = lbl_806D98E0 + scale;
if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
}
if (g_flowCaptionKind == 27) {
g_flowCaptionSprite->scaleY = lbl_806D9934 * (float)g_flowCaptionTimer;
if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
}
}
if (g_flowCaptionState == 4 && !active) {
Sprite_Destroy(g_flowCaptionSprite, 1);
g_flowCaptionSprite = 0;
g_flowCaptionTimer = 0;
g_flowCaptionState = 0;
}
}
FlowTimer_UpdateDigits();
if (g_flowCoinSprite) {
int coins = CreditMgr_GetCoinCount(0, g_flowCoinPlayer);
int cost = CreditMgr_GetCoinsPerCredit(g_flowCoinPlayer);
int coinTens = coins / 10;
int coinUnits = coins % 10;
int costTens = cost / 10;
int costUnits = cost % 10;
if (cost != -1) {
if (coinTens != 0) {
*g_flowCoinTensDigit = 0x1D63 + coinTens;
*g_flowCoinUnitsDigit = 0x1D63 + coinUnits;
} else {
*g_flowCoinTensDigit = -1;
*g_flowCoinUnitsDigit = 0x1D63 + coinUnits;
}
if (costTens != 0) {
*g_flowCostTensDigit = 0x1D63 + costTens;
*g_flowCostUnitsDigit = 0x1D63 + costUnits;
} else {
*g_flowCostTensDigit = 0x1D63 + costUnits;
*g_flowCostUnitsDigit = -1;
}
}
}
if (g_flowHintFade > 0) {
g_flowHintAlpha += 0.125;
if (g_flowHintAlpha >= 1.0f) {
g_flowHintAlpha = 1.0f;
g_flowHintFade = 0;
}
}
if (g_flowHintFade < 0) {
g_flowHintAlpha -= 0.08333333333333333;
if (g_flowHintAlpha <= 0.0f) {
g_flowHintAlpha = 0.0f;
g_flowHintFade = 0;
}
}
if (g_flowHintAlpha > lbl_806D9890) {
if (g_flowHintSpriteA) Sprite_AdvanceAnim(g_flowHintSpriteA, lbl_806D9924);
if (g_flowHintSpriteB) Sprite_AdvanceAnim(g_flowHintSpriteB, lbl_806D9924);
}
if (g_screenFadeIn) {
if (g_screenFadeLevel < 5) ++g_screenFadeLevel;
}
if (g_screenFadeOut) {
if (g_screenFadeLevel > 0) --g_screenFadeLevel;
if (g_screenFadeLevel == 0) g_screenFadeOut = 0;
}
return -2;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8BD8.cpp (0x801b8bd8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
#include "game/FlowScene.h"
#include "game/SpritePairOwner.h"
extern "C"{
extern Sprite *g_flowBgSprite, *g_flowBannerSprite, *g_flowGuideSprite, *g_flowCaptionSprite;
extern Sprite *g_flowCoinSprite, *g_flowHintSpriteA, *g_flowHintSpriteB;
extern Sprite *g_flowTimerDigitSprites[3], *g_flowTimerRingSprites[4];
extern unsigned char g_screenFadeIn, g_screenFadeOut;
extern signed char g_flowTimerDigitStyle, g_flowTimerRingStyle;
extern signed char g_flowHintVariant;
extern signed char g_screenFadeLevel;
extern float g_screenFadeY, g_flowHintAlpha;
void SprSlot_Create(int, int, int, int, int);
void SprSlot_SetScale(float, float);
void SprSlot_SetPos(float, float);
void SprSlot_SetColor(float, float, float, float);
void SprSlot_Commit();
void SpriteHandle_DrawAllLayersThunk1();
}
extern "C"const float lbl_806D9890;
void clFlow::Draw() {
if (g_flowBgSprite) SpriteAnim_Draw(g_flowBgSprite);
if (g_flowBannerSprite) SpriteAnim_Draw(g_flowBannerSprite);
if (g_flowGuideSprite) SpriteAnim_Draw(g_flowGuideSprite);
if (g_flowCaptionSprite) SpriteAnim_Draw(g_flowCaptionSprite);
if (child) child->Draw();
if (g_screenFadeIn || g_screenFadeOut) {
SprSlot_Create(2, 6, 0, 0, 0);
SprSlot_SetScale(640.0f, 480.0f);
SprSlot_SetPos(320.0f, 240.0f);
SprSlot_SetColor(255.0f, 255.0f, 255.0f, (float)(255 - g_screenFadeLevel * 25));
SprSlot_Commit();
SprSlot_Create(0x1B12, 6, 0, 0, 0);
SprSlot_SetPos(320.0f, 374.0f + g_screenFadeY);
SprSlot_Commit();
SprSlot_Create(0x1B13, 6, 0, 0, 0);
SprSlot_SetPos(320.0f, 366.0f + g_screenFadeY);
SprSlot_Commit();
}
if (g_flowTimerRingStyle != -1 && g_flowTimerRingSprites[g_flowTimerRingStyle]) SpriteAnim_Draw(g_flowTimerRingSprites[g_flowTimerRingStyle]);
if (g_flowTimerDigitStyle != -1 && g_flowTimerDigitSprites[g_flowTimerDigitStyle]) SpriteAnim_Draw(g_flowTimerDigitSprites[g_flowTimerDigitStyle]);
if (g_flowCoinSprite) SpriteAnim_Draw(g_flowCoinSprite);
if (g_flowHintAlpha > lbl_806D9890) {
if (g_flowHintSpriteA) { g_flowHintSpriteA->alpha = g_flowHintAlpha; SpriteAnim_Draw(g_flowHintSpriteA); }
if (g_flowHintSpriteB) { g_flowHintSpriteB->alpha = g_flowHintAlpha; SpriteAnim_Draw(g_flowHintSpriteB); }
if (g_flowHintVariant == 0) SprSlot_Create(0x1875, 5, 0, 0, 0);
else SprSlot_Create(0x1875, 5, 0, 0, 0);
SprSlot_SetPos(244.0f, 450.0f);
SprSlot_SetColor(1.0f, 1.0f, 1.0f, g_flowHintAlpha);
SprSlot_Commit();
if (g_flowHintVariant == 0) SprSlot_Create(0x1874, 5, 0, 0, 0);
else SprSlot_Create(0x1874, 5, 0, 0, 0);
SprSlot_SetPos(400.0f, 450.0f);
SprSlot_SetColor(1.0f, 1.0f, 1.0f, g_flowHintAlpha);
SprSlot_Commit();
}
SpriteHandle_DrawAllLayersThunk1();
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/SetupBgSprites.cpp (0x801b8a80) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
extern "C"{
extern int g_gameMode;
extern int g_flowBannerState;
extern Sprite *g_flowBgSprite;
extern Sprite *g_flowBannerSprite;
void Sprite_Destroy(struct Sprite *, int);
}
extern "C"int SetupBgSprites(unsigned char enable) {
if (g_flowBannerState >= 0 && enable == 1) {
return 0;
}
if (g_flowBannerState == -1 && enable == 0) {
return 0;
}
if (enable) {
g_flowBannerState = 0;
switch (g_gameMode) {
case 1:
g_flowBgSprite = new Sprite(0x199, 1, 0);
break;
case 2:
g_flowBgSprite = new Sprite(0x198, 1, 0);
break;
case 0:
default:
g_flowBgSprite = new Sprite(0x197, 1, 0);
break;
}
g_flowBannerSprite = new Sprite(0x4B, 1, 0);
} else {
Sprite_Destroy(g_flowBgSprite, 1);
Sprite_Destroy(g_flowBannerSprite, 1);
g_flowBannerState = -1;
g_flowBgSprite = 0;
g_flowBannerSprite = 0;
}
return 1;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowModeBanner_SetAnim.c (0x801b89c8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowBgSprite;
extern struct Sprite *g_flowBannerSprite;
extern int g_gameMode;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
int FlowModeBanner_SetAnim(unsigned char flag) {
void *sprite = g_flowBannerSprite;
if (sprite == 0) {
return 0;
}
if (flag) {
Sprite_SetupAnim(sprite, 0x1E2, 1, 0);
} else {
switch (g_gameMode) {
case 1:
Sprite_SetupAnim(g_flowBgSprite, 0x199, 1, 0);
break;
case 2:
Sprite_SetupAnim(g_flowBgSprite, 0x198, 1, 0);
break;
case 0:
default:
Sprite_SetupAnim(g_flowBgSprite, 0x197, 1, 0);
break;
}
}
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowGuide_Open.cpp (0x801b8918) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
extern "C"{
extern Sprite *g_flowGuideSprite;
extern int g_flowGuideMsgId;
extern int g_flowGuideState;
extern unsigned char g_flowActive;
extern const float lbl_806D98F8;
extern const float lbl_806D98FC;
void Sprite_SetAnimParam_p11(void *sprite, int id, short value);
void fn_801A0550(struct Sprite *);
void Sprite_Destroy(struct Sprite *, int);
}
static inline void SpriteObj_SetPos(Sprite *sprite, float x, float y) {
sprite->x = x;
sprite->y = y;
}
extern "C"int FlowGuide_Open(int value) {
if (!g_flowActive) {
return 0;
}
Sprite_Destroy(g_flowGuideSprite, 1);
g_flowGuideMsgId = value;
g_flowGuideSprite = new Sprite(0xC8, 0, 0);
Sprite_SetAnimParam_p11(g_flowGuideSprite, 0x1AD4, value);
fn_801A0550(g_flowGuideSprite);
SpriteObj_SetPos(g_flowGuideSprite, lbl_806D98F8, lbl_806D98FC);
g_flowGuideState = 0;
return 1;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowGuide_SetText.c (0x801b8874) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowGuideSprite;
extern int g_flowGuideMsgId;
extern int g_flowGuideState;
extern unsigned char g_flowActive;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p10(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void SpriteAnim_SetFlag(struct Sprite *, int);
void Sprite_Destroy(struct Sprite *, int);
extern void *Alloc(unsigned long);
extern const float lbl_806D98F8;
extern const float lbl_806D98FC;
static inline void SpriteObj_SetPos_p10(struct Sprite *sprite, float x, float y) {
sprite->x = x;
sprite->y = y;
}
extern void Sprite_InitWithAnim(void *sprite, int anim, int loop, int arg);
int FlowGuide_SetText(int value) {
struct Sprite *sprite = g_flowGuideSprite;
if (sprite == 0) {
return 0;
}
if (g_flowGuideState != 1) {
return 0;
}
g_flowGuideMsgId = value;
Sprite_SetupAnim(sprite, 0x1DD, 0, 0);
Sprite_SetAnimParam_p10(g_flowGuideSprite, 0x1AD4, (short)value);
fn_801A0550(g_flowGuideSprite);
SpriteObj_SetPos_p10(g_flowGuideSprite, lbl_806D98F8, lbl_806D98FC);
SpriteAnim_SetFlag(g_flowGuideSprite, 1);
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowGuide_Close.c (0x801b87d8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowGuideSprite;
extern int g_flowGuideMsgId;
extern int g_flowGuideState;
extern unsigned char g_flowActive;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p9(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void SpriteAnim_SetFlag(struct Sprite *, int);
void Sprite_Destroy(struct Sprite *, int);
extern void *Alloc(unsigned long);
extern const float lbl_806D98F8;
extern const float lbl_806D98FC;
static inline void SpriteObj_SetPos_p9(struct Sprite *sprite, float x, float y) {
sprite->x = x;
sprite->y = y;
}
extern void Sprite_InitWithAnim(void *sprite, int anim, int loop, int arg);
int FlowGuide_Close(void) {
struct Sprite *sprite = g_flowGuideSprite;
if (sprite == 0) {
return 0;
}
if (g_flowGuideState != 1) {
return 0;
}
Sprite_SetupAnim(sprite, 0xC7, 0, 0);
Sprite_SetAnimParam_p9(g_flowGuideSprite, 0x1AD4, (short)g_flowGuideMsgId);
fn_801A0550(g_flowGuideSprite);
SpriteObj_SetPos_p9(g_flowGuideSprite, lbl_806D98F8, lbl_806D98FC);
SpriteAnim_SetFlag(g_flowGuideSprite, 0);
g_flowGuideState = 2;
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowGuide_IsActive.c (0x801b87b0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowGuideSprite;
extern int g_flowGuideState;
int FlowGuide_IsActive(void) {
if (g_flowGuideSprite != 0) {
return 1;
}
return g_flowGuideState != 0;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowCaption_Open.cpp (0x801b85dc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
extern "C"{
extern Sprite *g_flowCaptionSprite;
extern int g_flowCaptionTimer;
extern int g_flowCaptionKind;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
extern short g_flowCaptionParam;
void Sprite_SetAnimParam_p7(Sprite *sprite, short id, short value);
void SpriteAnim_SetFlag(struct Sprite *, int);
int FlowCaption_Open(int kind, unsigned char alt, short param);
}
int FlowCaption_Open(int kind, unsigned char alt, short param)
{
if (g_flowCaptionSprite != 0) {
return 0;
}
g_flowCaptionTimer = 0;
g_flowCaptionKind = kind;
g_flowCaptionAlt = alt;
g_flowCaptionParam = param;
if (kind == 0x1B) {
if (alt) {
g_flowCaptionSprite = new Sprite(0x18E, 1, 0);
} else {
g_flowCaptionSprite = new Sprite(0x184, 1, 0);
}
g_flowCaptionSprite->SetPos(320.0f, 210.0f);
g_flowCaptionSprite->SetScaleY(0.0f);
SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
g_flowCaptionState = 2;
return 1;
}
if (kind == 0xD) {
Sprite *s = new Sprite(0x1C, 1, 0);
g_flowCaptionSprite = s;
Sprite_SetAnimParam_p7(s, 0x1D3E, param);
g_flowCaptionSprite->SetPos(320.0f, 348.0f);
}
if (kind == 0x15) {
if (alt) {
g_flowCaptionSprite = new Sprite(0x18E, 1, 0);
} else {
g_flowCaptionSprite = new Sprite(0x184, 1, 0);
}
g_flowCaptionSprite->SetPos(320.0f, 191.0f);
}
g_flowCaptionState = 0;
return 1;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowCaption_Decide.c (0x801b8540) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowCaptionSprite;
extern int g_flowCaptionTimer;
extern int g_flowCaptionKind;
extern signed char g_flowCaptionState;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p6(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
int FlowCaption_Decide(int value) {
void *sprite = g_flowCaptionSprite;
if (sprite == 0) {
return 0;
}
if (g_flowCaptionState != 1) {
return 0;
}
g_flowCaptionTimer = 0;
g_flowCaptionState = 2;
if (g_flowCaptionKind == 0xD) {
Sprite_SetupAnim(sprite, 0x1A, 0, 0);
Sprite_SetAnimParam_p6(g_flowCaptionSprite, 0x1D3E, value);
fn_801A0550(g_flowCaptionSprite);
}
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowCaption_SetValue.c (0x801b84b4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowCaptionSprite;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p5(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void SpriteAnim_SetFlag(struct Sprite *, int);
int FlowCaption_SetValue(int value) {
void *sprite = g_flowCaptionSprite;
if (sprite == 0) {
return 0;
}
if (g_flowCaptionState != 1) {
return 0;
}
Sprite_SetupAnim(sprite, 0x167, 0, 0);
Sprite_SetAnimParam_p5(g_flowCaptionSprite, 0x1D3E, value);
fn_801A0550(g_flowCaptionSprite);
SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowCaption_Exit.c (0x801b8434) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowCaptionSprite;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p4(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void SpriteAnim_SetFlag(struct Sprite *, int);
int FlowCaption_Exit(void) {
void *sprite = g_flowCaptionSprite;
if (sprite == 0) {
return 0;
}
if (g_flowCaptionState != 3) {
return 0;
}
if (g_flowCaptionAlt) {
Sprite_SetupAnim(sprite, 0x39, 1, 0);
} else {
Sprite_SetupAnim(sprite, 0x37, 1, 0);
}
g_flowCaptionState = 4;
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowCaption_Close.c (0x801b8398) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *g_flowCaptionSprite;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p3(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void SpriteAnim_SetFlag(struct Sprite *, int);
int FlowCaption_Close(int value) {
void *sprite = g_flowCaptionSprite;
if (sprite == 0) {
return 0;
}
if (g_flowCaptionState <= 1) {
Sprite_SetupAnim(sprite, 0x1B, 0, 0);
Sprite_SetAnimParam_p3(g_flowCaptionSprite, 0x1D3E, value);
fn_801A0550(g_flowCaptionSprite);
} else {
Sprite_SetupAnim(sprite, 0x13, 1, 0);
}
g_flowCaptionState = 4;
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/InitBGM.c (0x801b833c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern unsigned char g_flowBgmStarted;
extern void clStream_StopAll(void);
extern void ClSound_PlayBgmStream(int stream, int flag);
extern unsigned char fn_801932F8(void);
extern void clStream_setVolume(int stream, unsigned char vol);

#pragma exceptions on

int InitBGM(void) {
if (g_flowBgmStarted != 0) {
return 0;
}
clStream_StopAll();
ClSound_PlayBgmStream(1, 0);
clStream_setVolume(1, fn_801932F8());
g_flowBgmStarted = 1;
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowTimer_Set.c (0x801b8154) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern const float lbl_806D9890, lbl_806D98B0, lbl_806D98B4, lbl_806D98B8, lbl_806D98BC, lbl_806D98C0, lbl_806D98C4, lbl_806D98C8, lbl_806D98CC, lbl_806D98D0, lbl_806D98D4, lbl_806D98D8, lbl_806D98DC, lbl_806D98E0, lbl_806D98E4;
extern const float lbl_806D9898;
extern signed char g_flowTimerBeepsLeft, g_flowTimerDigitStyle, g_flowTimerRingStyle, g_flowTimerSecond;
extern float g_flowTimerShown, g_flowTimerValue;
extern void SoundMgr_Play(int);

#pragma exceptions on

int FlowTimer_Set(float value) {
unsigned char crossed;
if (lbl_806D98B0 <= value) return 0;
if (value < 0.0f || lbl_806D98B4 < value) g_flowTimerBeepsLeft = 6;
if (value < 0.0f) {
g_flowTimerDigitStyle = -1;
g_flowTimerRingStyle = -1;
g_flowTimerSecond = -1;
g_flowTimerShown = lbl_806D98B8;
g_flowTimerValue = lbl_806D98B8;
return 1;
}
crossed = 0;
switch (g_flowTimerBeepsLeft) {
case 6:
if (lbl_806D9898 >= value && value >= lbl_806D98BC) crossed = 1;
break;
case 5:
if (lbl_806D98C0 >= value && value >= lbl_806D98C4) crossed = 1;
break;
case 4:
if (lbl_806D98C8 >= value && value >= lbl_806D98CC) crossed = 1;
break;
case 3:
if (lbl_806D98D0 >= value && value >= lbl_806D98D4) crossed = 1;
break;
case 2:
if (lbl_806D98D8 >= value && value >= lbl_806D98DC) crossed = 1;
break;
case 1:
if (lbl_806D98E0 >= value && value >= lbl_806D98E4) crossed = 1;
break;
}
if (crossed) {
SoundMgr_Play(3);
--g_flowTimerBeepsLeft;
}
g_flowTimerValue = value;
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlowTimer_UpdateDigits.c (0x801b7ef8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct CountdownSprites {
void *digits[3];
void *transitions[4];
unsigned short *glyphs[5];
} CountdownSprites;
extern const float lbl_806D9898;
extern const double lbl_806D98A0;
extern signed char g_flowTimerDigitStyle, g_flowTimerRingStyle, g_flowTimerSecond;
extern float g_flowTimerShown, g_flowTimerValue;
extern double modf(double, double *);
extern void Sprite_SetAnimTime(void *, float);

#pragma exceptions on

int FlowTimer_UpdateDigits(void) {
double integral;
double phase;
int digit;
if (g_flowTimerValue < 0.0f) return 0;
if (g_flowTimerShown != g_flowTimerValue) {
digit = (int)g_flowTimerValue;
if ((float)digit >= 10.0f) {
g_flowTimerDigitStyle = 0;
*g_flowTimerDigitParams[1] = 0x1842 + digit / 10;
*g_flowTimerDigitParams[0] = 0x1842 + digit % 10;
} else if ((float)digit >= lbl_806D9898) {
g_flowTimerDigitStyle = 1;
*g_flowTimerDigitParams[2] = 0x1842 + digit % 10;
} else {
g_flowTimerDigitStyle = 2;
*g_flowTimerDigitParams[4] = 0x184C + digit % 10;
}
phase = modf(g_flowTimerValue, &integral);
if ((signed char)integral != g_flowTimerSecond) {
if ((signed char)integral >= 6) {
if (g_flowTimerSecond < -1) g_flowTimerRingStyle = 0;
else g_flowTimerRingStyle = 1;
} else {
if (g_flowTimerSecond >= 6) g_flowTimerRingStyle = 2;
else g_flowTimerRingStyle = 3;
}
g_flowTimerSecond = (signed char)integral;
}
phase = lbl_806D98A0 - phase;
Sprite_SetAnimTime(g_flowTimerDigitSprites[g_flowTimerDigitStyle], (float)phase);
Sprite_SetAnimTime(g_flowTimerRingSprites[g_flowTimerRingStyle], (float)phase);
g_flowTimerShown = g_flowTimerValue;
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


C_REGION_END

#pragma use_lmw_stmw on
#include "game/SpritePairOwner.h"

extern "C" {
extern Sprite *g_flowCoinSprite;
extern int g_flowCoinPlayer;
extern short *g_flowCoinTensDigit, *g_flowCoinUnitsDigit, *g_flowCostTensDigit, *g_flowCostUnitsDigit;
extern const float lbl_806D9888, lbl_806D988C;
int CreditMgr_GetCoinCount(int, int);
int CreditMgr_GetCoinsPerCredit(int);
short *SpriteAnim_FindParam(Sprite *, short);
void Sprite_SetAnimParam(Sprite *, int, int);
void Sprite_Destroy(struct Sprite *, int);
}

static inline void SetPosition(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

extern "C" void FlowCoinDisplay_Show(int player) {
    if (player != -1 && g_flowCoinSprite != 0) return;
    if (player == -1 && g_flowCoinSprite == 0) return;
    if (player != -1) {
        int coins = CreditMgr_GetCoinCount(0, player);
        int cost = CreditMgr_GetCoinsPerCredit(player);
        g_flowCoinPlayer = player;
        int coinsTens = coins / 10;
        int coinsUnits = coins % 10;
        int costTens = cost / 10;
        int costUnits = cost % 10;
        g_flowCoinSprite = new Sprite(0x17E, 1, 0);
        g_flowCoinTensDigit = SpriteAnim_FindParam(g_flowCoinSprite, 0x1D63);
        g_flowCoinUnitsDigit = SpriteAnim_FindParam(g_flowCoinSprite, 0x1D64);
        g_flowCostTensDigit = SpriteAnim_FindParam(g_flowCoinSprite, 0x1D65);
        g_flowCostUnitsDigit = SpriteAnim_FindParam(g_flowCoinSprite, 0x1D66);
        SetPosition(g_flowCoinSprite, lbl_806D9888, lbl_806D988C);
        SpriteAnim_SetFlag(g_flowCoinSprite, 1);
        g_flowCoinSprite->layer = 7;
        if (cost != -1) {
            if (coinsTens != 0) {
                *g_flowCoinTensDigit = coinsTens + 0x1D63;
                *g_flowCoinUnitsDigit = coinsUnits + 0x1D63;
            } else {
                *g_flowCoinTensDigit = -1;
                *g_flowCoinUnitsDigit = coinsUnits + 0x1D63;
            }
            if (costTens != 0) {
                *g_flowCostTensDigit = costTens + 0x1D63;
                *g_flowCostUnitsDigit = costUnits + 0x1D63;
            } else {
                *g_flowCostTensDigit = costUnits + 0x1D63;
                *g_flowCostUnitsDigit = -1;
            }
        } else {
            Sprite_SetAnimParam(g_flowCoinSprite, 0x1D62, 0x1D6D);
            *g_flowCoinTensDigit = -1;
            *g_flowCoinUnitsDigit = -1;
            *g_flowCostTensDigit = -1;
            *g_flowCostUnitsDigit = -1;
        }
    } else {
        Sprite_Destroy(g_flowCoinSprite, 1);
        g_flowCoinSprite = 0;
    }
}
#pragma use_lmw_stmw reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void PlaySelectChangeSE(void) {
    SoundMgr_Play(5);
}

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

#pragma exceptions on
void PlayCursorMoveSE(void) {
    SoundMgr_Play(6);
}
#pragma exceptions reset

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void PlayDecideSE(void) {
    SoundMgr_Play(8);
}

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void PlayKeyPressSE(void) {
    SoundMgr_Play(9);
}

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void PlayNameDecideSE(void) {
    SoundMgr_Play(8);
}

#pragma cplusplus reset

#pragma cplusplus off
/* Plays the course-name voice for a course index. */
void SoundMgr_Play(int id);
int isJapanese(void);

void PlayCourseNameVoice(unsigned int course) {
    int id;

    switch (course) {
    case 1:
        id = 0xEC;
        break;
    case 2:
        id = 0x101;
        break;
    case 3:
        id = 0x116;
        break;
    case 4:
        id = 0x12B;
        break;
    case 5:
        id = 0x141;
        break;
    case 6:
        id = 0x156;
        break;
    case 7:
        id = 0x16B;
        break;
    case 8:
        id = 0x180;
        break;
    case 9:
        id = 0x195;
        break;
    case 10:
        if (isJapanese() == 0) {
            id = 0x1AA;
        } else {
            id = 0x1BF;
        }
        break;
    case 11:
        id = 0x1C0;
        break;
    case 12:
        id = 0x1D5;
        break;
    case 0:
    default:
        id = 0xD7;
        break;
    }
    SoundMgr_Play(id);
}

#pragma cplusplus reset

#pragma exceptions off
#pragma cplusplus off
extern unsigned char g_screenFadeIn;
extern unsigned char g_screenFadeOut;
extern float g_screenFadeY;
extern signed char g_screenFadeLevel;

void StartScreenFade(float duration) {
    if (g_screenFadeIn == 0) {
        g_screenFadeIn = 1;
        g_screenFadeOut = 0;
        g_screenFadeY = duration;
    }
}

void EndScreenFade(unsigned char reset) {
    if (reset) {
        g_screenFadeIn = 0;
        g_screenFadeOut = 0;
        g_screenFadeLevel = 0;
        return;
    }
    if (g_screenFadeIn == 1) {
        g_screenFadeIn = 0;
        g_screenFadeOut = 1;
    }
}


#pragma cplusplus reset
#pragma exceptions reset
