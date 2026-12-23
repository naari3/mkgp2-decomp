/*
 * 0x801B7B04..0x801BA1A4: clFlow, the menu flow, and clFlowProcess, the base
 * of the menu steps. One TU (the data puts the course tables, clFlow's table,
 * the jump tables and clFlowProcess's table in that order). -inline deferred,
 * so the functions are in reverse address order. The middle is the old
 * FlowTimer_UpdateDigits.c patchwork (tools/merge_tus.py; names suffixed _pN, mapped back
 * in tools/extab_user_renames.json); the clFlow members still read the object
 * through their part's view type.
 */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"
#include "game/types/c_region.h"
#include "game/types/PlayerData.h"
#include "game/types/clButtonLamp.h"
C_REGION_BEGIN
/* 18 TUs merged by tools/merge_tus.py, .text 0x801b7ef8..0x801ba034.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== .bss pool: countdown sprites, used through the section anchor by FlowTimer_UpdateDigits and __ct__6clFlowFv ==== */
/* defined in C++ mode: a C++ TU lays .bss out in definition order, a C TU in first-use order */
#include "game/types/size_t.h"
C_REGION_END
#include "game/types/Sprite.h"
extern "C" {
Sprite *g_flowTimerDigitSprites[3];
Sprite *g_flowTimerRingSprites[4];
short *g_flowTimerDigitParams[5];
}
C_REGION_BEGIN

/* .sdata: reset to -1 when the flow ends (clFlow::~clFlow). */
int g_flowBannerState = -1;
#include "game/types/CupCourseEntry.h"
#include "game/types/CourseSelectEntry.h"
CupCourseEntry g_cupCourseEntries[9][8] = {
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

CourseSelectEntry g_courseSelectEntries[16] = {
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

#include "game/types/clJobRunner.h"
#define CLFLOWPROCESS_PURE
#include "game/types/clFlowProcess.h"
/* The menu flow: owns the current menu scene (child) and the countdown,
 * coin and fade sprites shared by the menu screens. */
class clFlow : public clJobRunner {
public:
    clFlow();
    virtual int Update();
    virtual void Draw();
    virtual ~clFlow();
    unsigned char finished;
    clFlowProcess *child;
};

clFlowProcess::clFlowProcess() {}
clFlowProcess::~clFlowProcess() {}
extern "C" clFlow *clFlow_Create(void) {
    return new clFlow;
}

extern "C" {
#include "game/types/CourseSelectEntry.h"

#include "game/types/CupCourseEntry.h"

extern CourseSelectEntry g_courseSelectEntries[];
extern CupCourseEntry g_cupCourseEntries[][8];
extern int g_roundIndex;
extern int g_cupId;

CupCourseEntry *CupCourse_GetRoundEntry(int round) {
    int cup;

    if (round == -1) {
        round = g_roundIndex;
    }
    if (g_cupId == CUP_YI) {
        cup = 0;
    } else if (g_cupId == CUP_MR) {
        cup = 1;
    } else if (g_cupId == CUP_DN) {
        cup = 2;
    } else if (g_cupId == CUP_DK) {
        cup = 3;
    } else if (g_cupId == CUP_WC) {
        cup = 4;
    } else if (g_cupId == CUP_PC) {
        cup = 5;
    } else if (g_cupId == CUP_KP) {
        cup = 6;
    } else if (g_cupId == CUP_RB) {
        cup = 7;
    } else {
        cup = 0;
    }
    return &g_cupCourseEntries[cup][round];
}

CourseSelectEntry *GetCourseSelectEntry(int idx) {
    if (idx < 0) {
        idx = 0;
    }
    if (idx > 15) {
        idx = 15;
    }
    return &g_courseSelectEntries[idx];
}

} /* extern "C" */

/* ==== game/fn_801B9928.cpp (0x801b9928) ==== */
C_REGION_END
void operator delete(void *) throw();
#include "game/types/MenuMode.h"
extern "C"{
extern int g_cupId, g_gameMode, g_roundIndex;
extern PlayerData g_playerData;
void __dt__21ItemSelectChildSpriteFv(MenuWidget *, int);
void JobRunner_Destroy(); void CupRoundTable_Destroy();
void DisplayBuffers_Reset(); int GetTableVariant();
clSceneInterface *clMnSystem_Create();
MenuModeBase *__dynamic_cast(clSceneInterface *, int, char *, char *, int);
void CupRoundTable_GetInstance(); void JobRunner_GetInstance();
void CreditHud_Draw(CreditHud *); void CreditHud_Update(CreditHud *);
void SetTimerModeEnabled(int); void SetCourseParams(int,int,int,int);
int VSMode_SeedRandomItemSequence(int,int,int);
int GetDisplayBufferIndex();
int RaceSlot_InitSlot(int, int, int, int, int);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
void SetKartVariant(int); void SetTableVariant(int);
void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void __dt__11clJobRunnerFv(void *, int);
}
#include "game/FlowScene.h"
/* The flow scenes (each defined in its own unit), seen here only to be
 * created; the constructors are in those units. */
/* The flow scenes this file creates. clFlowGpPlease and clFlowBtPlease
 * are size-only stand-ins: each holds a std::list, and with <list> (MSL
 * C++ headers) this
 * unit emits std::sqrtf's weak _half/_three statics. clFlow links before
 * every other unit that has them, so its copy would be the one kept, while
 * the target keeps them behind it (tried 12-22: .sdata2 16 bytes long). */
#include "game/types/clFlowTitle.h"
#include "game/types/clFlowEntry.h"
#include "game/types/clFlowFigure.h"
#include "game/types/clFlowEntryBT.h"
#include "game/types/clFlowFigureBT.h"
#include "game/types/clFlowCard.h"
#include "game/types/clFlowClass.h"
#include "game/types/clFlowChara.h"
#include "game/types/clFlowKart.h"
#include "game/types/clFlowNamcam.h"
#include "game/types/clFlowCup.h"
#include "game/types/clFlowRound.h"
#include "game/clFlowCourse.h"
#include "game/types/clFlowRoulette.h"
#include "game/types/clFlowItem.h"
struct clFlowGpPlease : clFlowProcess { char state[0x1c - 4]; clFlowGpPlease(); int Update(); void Draw(); };
#include "game/types/clFlowTaPlease.h"
struct clFlowBtPlease : clFlowProcess { char state[0x3c - 4]; clFlowBtPlease(); int Update(); void Draw(); };

extern "C"{
extern "C" { extern Sprite *g_flowTimerDigitSprites[3]; extern Sprite *g_flowTimerRingSprites[4]; extern short *g_flowTimerDigitParams[5]; }
extern void *__vt__6clFlow[];
/* The flow's zero data (.sbss 0x806D17F0..0x806D1860), in address order;
 * the continue flags are read by the continue scenes and the HUD. */
unsigned char g_continueChosen;
unsigned char g_continueAsBattleGuest;
unsigned char g_continueAfterGpClear;
unsigned char g_flowActive;
unsigned char g_flowBgmStarted;
Sprite *g_flowBgSprite;
Sprite *g_flowBannerSprite;
Sprite *g_flowGuideSprite;
int g_flowGuideMsgId;
int g_flowGuideState;
Sprite *g_flowCaptionSprite;
int g_flowCaptionTimer;
int g_flowCaptionKind;
signed char g_flowCaptionState;
unsigned char g_flowCaptionAlt;
short g_flowCaptionParam;
signed char g_flowTimerDigitStyle;
signed char g_flowTimerRingStyle;
signed char g_flowTimerSecond;
Sprite *g_flowCoinSprite;
int g_flowCoinPlayer;
short *g_flowCoinTensDigit;
short *g_flowCoinUnitsDigit;
short *g_flowCostTensDigit;
short *g_flowCostUnitsDigit;
float g_flowTimerShown;
float g_flowTimerValue;
Sprite *g_flowHintSpriteA;
Sprite *g_flowHintSpriteB;
float g_flowHintAlpha;
signed char g_flowHintFade;
signed char g_flowHintVariant;
signed char g_flowTimerBeepsLeft;
unsigned char g_screenFadeIn;
unsigned char g_screenFadeOut;
float g_screenFadeY;
signed char g_screenFadeLevel;
extern unsigned char g_continueChosen, g_continueAsBattleGuest, g_continueAfterGpClear, g_flowActive, g_flowBgmStarted;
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
void Frame_SetClearColor(int,int,int,int);
void PcbLink_Destroy(); void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void ProcessSystemTick(int); void PcbSlot_ResetScratchAreas(); void CommBroadcast_ClearTable(); void SyncSlot_Reset();
void PreloadResource(int); int FlowTimer_Set(float);
void *StrPcb_GetInstance(); void StrPcb_ForceRun_Neutral(void *); void StrPcb_ResetCommands_Neutral(void *, int);
int CountPeersWithRole(int); void SetLocalPcbRole(int); void SetTimerModeEnabled(int);
unsigned char PlayerData_IsCurrentCupStageCleared(void *);
void FlowCoinDisplay_Show(int);
}

inline Sprite::Sprite(int a, int b, float x, float y) {
    float scale = 1.0f;
    float zero = 0.0f;
    Sprite_CreateWithParams(this, a, b, x, y, scale, scale, zero, zero);
}
struct CourseInputImpl {
    void *vt;
    unsigned char enabled, flag5, flag6;
    int fields[8];
};
extern "C"{ extern void *clMenuInput_data_803FDF28[], *clMenuInput_vtable_803FDF40[]; void *Alloc(unsigned long); }
inline void CourseEnsureInput() {
    if (((g_pInputState) == 0 ? 0 : (g_pInputState)) == 0) {
        CourseInputImpl *p = (CourseInputImpl *)Alloc(0x28);
        if (p) {
            p->vt = clMenuInput_data_803FDF28;
            g_pInputState = (InputState *)p;
            p->vt = clMenuInput_vtable_803FDF40;
            p->enabled = 0;
            p->flag5 = 1;
            p->flag6 = 1;
            p->fields[0] = 0;
            p->fields[1] = 0;
            p->fields[2] = 0;
            p->fields[3] = 0;
            p->fields[4] = 0;
            p->fields[5] = 0;
            p->fields[6] = 0;
            p->fields[7] = 0;
        }
    }
    StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
    StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
}
clFlow::clFlow() {
    Frame_SetClearColor(0, 0, 0, 0);
    delete (VObject *)g_pInputState;
    g_pInputState = 0;
    PcbLink_Destroy();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    ProcessSystemTick(0);
    PcbSlot_ResetScratchAreas();
    CommBroadcast_ClearTable();
    SyncSlot_Reset();
    PreloadResource(0x186E);
    PreloadResource(0x186F);
    PreloadResource(0x1870);
    PreloadResource(0x1871);
    PreloadResource(0x1872);
    PreloadResource(0x1873);
    PreloadResource(0x1874);
    PreloadResource(0x1875);
    ProcessSystemTick(0);
    finished = 0;
    g_flowActive = 1;
    g_flowBgmStarted = 0;
    g_flowBannerState = -1;
    g_flowBgSprite = 0;
    g_flowBannerSprite = 0;
    g_flowGuideSprite = 0;
    g_flowGuideMsgId = 0;
    g_flowGuideState = 0;
    g_flowCaptionSprite = 0;
    g_flowCaptionTimer = 0;
    g_flowCaptionState = 0;
    g_flowCaptionAlt = 0;
    g_flowCoinSprite = 0;
    g_screenFadeIn = 0;
    g_screenFadeOut = 0;
    g_screenFadeY = 0.0f;
    g_screenFadeLevel = 0;
    FlowTimer_Set((-1.0f));
    g_flowTimerDigitSprites[0] = new Sprite(0xA2, 1, 0);
    g_flowTimerDigitSprites[1] = new Sprite(0xA1, 1, 0);
    g_flowTimerDigitSprites[2] = new Sprite(0xA0, 1, 0);
    g_flowTimerDigitParams[0] = SpriteAnim_FindParam(g_flowTimerDigitSprites[0], 0x1842);
    g_flowTimerDigitParams[1] = SpriteAnim_FindParam(g_flowTimerDigitSprites[0], 0x1843);
    g_flowTimerDigitParams[2] = SpriteAnim_FindParam(g_flowTimerDigitSprites[1], 0x1842);
    g_flowTimerDigitParams[4] = SpriteAnim_FindParam(g_flowTimerDigitSprites[2], 0x184C);
    g_flowTimerRingSprites[0] = new Sprite(0xA6, 1, 0);
    g_flowTimerRingSprites[1] = new Sprite(0xA5, 1, 0);
    g_flowTimerRingSprites[2] = new Sprite(0xA4, 1, 0);
    g_flowTimerRingSprites[3] = new Sprite(0xA3, 1, 0);
    {
        int i;
        for (i = 0; i < 3; i++) g_flowTimerDigitSprites[i]->SetPos(584.0f, 64.0f);
        for (i = 0; i < 4; i++) g_flowTimerRingSprites[i]->SetPos(584.0f, 56.0f);
    }
    g_flowHintSpriteA = new Sprite(0x74, 1, 346.0f, 454.0f);
    g_flowHintSpriteB = new Sprite(0x4A, 1, 192.0f, 450.0f);
    g_flowHintAlpha = 0.0f;
    g_flowHintFade = 0;
    g_flowHintVariant = 9;
    ProcessSystemTick(0);
    if (g_continueChosen) {
        if (g_continueAsBattleGuest) {
            CourseEnsureInput();
            if (CountPeersWithRole(-1) == 1) {
                SetLocalPcbRole(0);
                g_gameMode = GAMEMODE_GP;
                SetTimerModeEnabled(0);
            }
            child = new clFlowClass;
        } else if (g_gameMode == GAMEMODE_VS) {
            CourseEnsureInput();
            g_gameMode = GAMEMODE_GP;
            child = new clFlowClass;
        } else if (g_continueAfterGpClear) {
            CourseEnsureInput();
            if (PlayerData_IsCurrentCupStageCleared(&g_playerData))
                child = new clFlowCup;
            else
                child = new clFlowRound;
        } else {
            CourseEnsureInput();
            child = new clFlowChara;
        }
    } else
        child = new clFlowTitle;
    g_continueChosen = 0;
    g_continueAsBattleGuest = 0;
    g_continueAfterGpClear = 0;
    FlowCoinDisplay_Show(0);
    PcbLink_GetInstance()->SetEnabled(1);
    PcbLink_GetInstance()->SetStatus(1);
}

/* ==== game/fn_801B9740.cpp (0x801b9740) ==== */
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
void FlowCoinDisplay_Show(int arg);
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
        if (clStream_IsPlaying(BGM_SYS_SLT)) {
            clStream_stop(BGM_SYS_SLT);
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
C_REGION_BEGIN

/* ==== game/Update__6clFlowFv.cpp (0x801b8ec0) ==== */
C_REGION_END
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
void SpriteHandle_DrawAllLayersThunk1();
}
extern "C"{
void CGameCoin_ProcessInput(InputState *);
void CardSession_Step();
void GXDrawDone(); void SpriteHandle_ResetAll(); void clRom_PurgeAll();

int FlowTimer_UpdateDigits();
int CreditMgr_GetCoinsPerCredit(int);
extern int g_flowBannerState, g_flowGuideMsgId, g_flowGuideState, g_flowCaptionTimer, g_flowCaptionKind, g_flowCoinPlayer;
extern signed char g_flowHintFade;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
extern short g_flowCaptionParam;
extern short *g_flowCoinTensDigit, *g_flowCoinUnitsDigit, *g_flowCostTensDigit, *g_flowCostUnitsDigit;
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
            child = new clFlowTitle;
            break;
        case 7:
            child = new clFlowEntry;
            break;
        case 6:
            child = new clFlowFigure;
            break;
        case 49:
            child = new clFlowEntryBT;
            break;
        case 48:
            child = new clFlowFigureBT;
            break;
        case 9:
            child = new clFlowCard;
            break;
        case 11:
            child = new clFlowClass;
            break;
        case 13:
            child = new clFlowChara;
            break;
        case 15:
            child = new clFlowKart;
            break;
        case 19:
            child = new clFlowNamcam;
            break;
        case 21:
            child = new clFlowCup;
            break;
        case 27:
            child = new clFlowRound;
            break;
        case 23:
            child = new clFlowCourse;
            break;
        case 25:
            child = new clFlowCourse;
            break;
        case 34:
            child = new clFlowRoulette;
            break;
        case 33:
            child = new clFlowItem;
            break;
        case 37:
            child = new clFlowGpPlease;
            break;
        case 38:
            child = new clFlowTaPlease;
            break;
        case 39:
            child = new clFlowBtPlease;
            break;
        case 42: finished = 1; break;
        case 0:
        case 1:
        default: break;
        }
    }
    if (g_flowBannerState != -1) {
        if (g_flowBgSprite) Sprite_AdvanceAnim(g_flowBgSprite, 0.0165f);
        if (g_flowBannerSprite) {
            if (g_flowBannerState == 0) {
                if (!Sprite_AdvanceAnim(g_flowBannerSprite, 0.0165f)) {
                    Sprite_SetupAnim(g_flowBannerSprite, 0x4C, 1, 0);
                    SpriteAnim_SetFlag(g_flowBannerSprite, 1);
                    ++g_flowBannerState;
                }
            } else if (g_flowBannerState == 1)
                Sprite_AdvanceAnim(g_flowBannerSprite, 0.0165f);
        }
    }
    if (g_flowGuideSprite) {
        unsigned char active = Sprite_AdvanceAnim(g_flowGuideSprite, 0.0165f);
        if (g_flowGuideState == 0 && !active) {
            Sprite_SetupAnim(g_flowGuideSprite, 0x1DD, 0, 0);
            Sprite_SetAnimParam(g_flowGuideSprite, 0x1AD4, (short)g_flowGuideMsgId);
            SpriteAnim_Preload(g_flowGuideSprite);
            Sprite *sprite = g_flowGuideSprite;
            sprite->x = (-26.0f);
            sprite->y = 45.0f;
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
        unsigned char active = Sprite_AdvanceAnim(g_flowCaptionSprite, 0.0165f);
        if (g_flowCaptionState == 0 && !active) {
            if (g_flowCaptionKind == 13) {
                Sprite_SetupAnim(g_flowCaptionSprite, 0x167, 1, 0);
                Sprite_SetAnimParam(g_flowCaptionSprite, 0x1D3E, g_flowCaptionParam);
            }
            if (g_flowCaptionKind == 21) {
                if (g_flowCaptionAlt)
                    Sprite_SetupAnim(g_flowCaptionSprite, 0x18E, 1, 0);
                else
                    Sprite_SetupAnim(g_flowCaptionSprite, 0x184, 1, 0);
            }
            SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
            ++g_flowCaptionState;
        }
        if (g_flowCaptionState == 2) {
            ++g_flowCaptionTimer;
            if (g_flowCaptionKind == 13 && !active) {
                Sprite_SetupAnim(g_flowCaptionSprite, 0x150, 1, 0);
                Sprite *sprite = g_flowCaptionSprite;
                sprite->x = 320.0f;
                sprite->y = 265.0f;
                SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
            }
            if (g_flowCaptionKind == 21) {
                int frame = g_flowCaptionTimer;
                float scale;
                float y;
                y = 210.0f + 1.8f * (float)frame;
                scale = 0.01f * (float)frame;
                g_flowCaptionSprite->y = y;
                g_flowCaptionSprite->scaleY = 1.0f + scale;
                if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
            }
            if (g_flowCaptionKind == 27) {
                g_flowCaptionSprite->scaleY = 0.11f * (float)g_flowCaptionTimer;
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
    if (g_flowHintAlpha > 0.0f) {
        if (g_flowHintSpriteA) Sprite_AdvanceAnim(g_flowHintSpriteA, 0.0165f);
        if (g_flowHintSpriteB) Sprite_AdvanceAnim(g_flowHintSpriteB, 0.0165f);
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
C_REGION_BEGIN

/* ==== game/fn_801B8BD8.cpp (0x801b8bd8) ==== */
C_REGION_END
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
void SpriteHandle_DrawAllLayersThunk1();
}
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
    if (g_flowHintAlpha > 0.0f) {
        if (g_flowHintSpriteA) {
            g_flowHintSpriteA->alpha = g_flowHintAlpha;
            SpriteAnim_Draw(g_flowHintSpriteA);
        }
        if (g_flowHintSpriteB) {
            g_flowHintSpriteB->alpha = g_flowHintAlpha;
            SpriteAnim_Draw(g_flowHintSpriteB);
        }
        if (g_flowHintVariant == 0)
            SprSlot_Create(0x1875, 5, 0, 0, 0);
        else
            SprSlot_Create(0x1875, 5, 0, 0, 0);
        SprSlot_SetPos(244.0f, 450.0f);
        SprSlot_SetColor(1.0f, 1.0f, 1.0f, g_flowHintAlpha);
        SprSlot_Commit();
        if (g_flowHintVariant == 0)
            SprSlot_Create(0x1874, 5, 0, 0, 0);
        else
            SprSlot_Create(0x1874, 5, 0, 0, 0);
        SprSlot_SetPos(400.0f, 450.0f);
        SprSlot_SetColor(1.0f, 1.0f, 1.0f, g_flowHintAlpha);
        SprSlot_Commit();
    }
    SpriteHandle_DrawAllLayersThunk1();
}
C_REGION_BEGIN

/* ==== game/SetupBgSprites.cpp (0x801b8a80) ==== */
C_REGION_END
extern "C"{
extern int g_gameMode;
extern int g_flowBannerState;
extern Sprite *g_flowBgSprite;
extern Sprite *g_flowBannerSprite;
}
extern "C" int SetupBgSprites(unsigned char enable) {
    if (g_flowBannerState >= 0 && enable == 1) {
        return 0;
    }
    if (g_flowBannerState == -1 && enable == 0) {
        return 0;
    }
    if (enable) {
        g_flowBannerState = 0;
        switch (g_gameMode) {
        case GAMEMODE_TA:
            g_flowBgSprite = new Sprite(0x199, 1, 0);
            break;
        case GAMEMODE_VS:
            g_flowBgSprite = new Sprite(0x198, 1, 0);
            break;
        case GAMEMODE_GP:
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
C_REGION_BEGIN

/* ==== game/FlowModeBanner_SetAnim.c (0x801b89c8) ==== */
extern "C" {
extern struct Sprite *g_flowBgSprite;
extern struct Sprite *g_flowBannerSprite;
extern int g_gameMode;
int FlowModeBanner_SetAnim(unsigned char flag) {
    void *sprite = g_flowBannerSprite;
    if (sprite == 0) {
        return 0;
    }
    if (flag) {
        Sprite_SetupAnim((struct Sprite *)sprite, 0x1E2, 1, 0);
    } else {
        switch (g_gameMode) {
        case GAMEMODE_TA:
            Sprite_SetupAnim(g_flowBgSprite, 0x199, 1, 0);
            break;
        case GAMEMODE_VS:
            Sprite_SetupAnim(g_flowBgSprite, 0x198, 1, 0);
            break;
        case GAMEMODE_GP:
        default:
            Sprite_SetupAnim(g_flowBgSprite, 0x197, 1, 0);
            break;
        }
    }
    return 1;
}
} /* extern "C" */

/* ==== game/FlowGuide_Open.cpp (0x801b8918) ==== */
C_REGION_END
extern "C"{
extern Sprite *g_flowGuideSprite;
extern int g_flowGuideMsgId;
extern int g_flowGuideState;
extern unsigned char g_flowActive;
}
static inline void SpriteObj_SetPos(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}
extern "C" int FlowGuide_Open(int value) {
    if (!g_flowActive) {
        return 0;
    }
    Sprite_Destroy(g_flowGuideSprite, 1);
    g_flowGuideMsgId = value;
    g_flowGuideSprite = new Sprite(0xC8, 0, 0);
    Sprite_SetAnimParam(g_flowGuideSprite, 0x1AD4, value);
    SpriteAnim_Preload(g_flowGuideSprite);
    SpriteObj_SetPos(g_flowGuideSprite, (-26.0f), 45.0f);
    g_flowGuideState = 0;
    return 1;
}
C_REGION_BEGIN

/* ==== game/FlowGuide_SetText.c (0x801b8874) ==== */
extern "C" {
extern struct Sprite *g_flowGuideSprite;
extern int g_flowGuideMsgId;
extern int g_flowGuideState;
extern unsigned char g_flowActive;
extern void *Alloc(unsigned long);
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
    Sprite_SetAnimParam(g_flowGuideSprite, 0x1AD4, (short)value);
    SpriteAnim_Preload(g_flowGuideSprite);
    SpriteObj_SetPos(g_flowGuideSprite, (-26.0f), 45.0f);
    SpriteAnim_SetFlag(g_flowGuideSprite, 1);
    return 1;
}
} /* extern "C" */

/* ==== game/FlowGuide_Close.c (0x801b87d8) ==== */
extern "C" {
extern struct Sprite *g_flowGuideSprite;
extern int g_flowGuideMsgId;
extern int g_flowGuideState;
extern unsigned char g_flowActive;
extern void *Alloc(unsigned long);
int FlowGuide_Close(void) {
    struct Sprite *sprite = g_flowGuideSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowGuideState != 1) {
        return 0;
    }
    Sprite_SetupAnim(sprite, 0xC7, 0, 0);
    Sprite_SetAnimParam(g_flowGuideSprite, 0x1AD4, (short)g_flowGuideMsgId);
    SpriteAnim_Preload(g_flowGuideSprite);
    SpriteObj_SetPos(g_flowGuideSprite, (-26.0f), 45.0f);
    SpriteAnim_SetFlag(g_flowGuideSprite, 0);
    g_flowGuideState = 2;
    return 1;
}

/* ==== game/FlowGuide_IsActive.c (0x801b87b0) ==== */
extern struct Sprite *g_flowGuideSprite;
extern int g_flowGuideState;
int FlowGuide_IsActive(void) {
    if (g_flowGuideSprite != 0) {
        return 1;
    }
    return g_flowGuideState != 0;
}
} /* extern "C" */

/* ==== game/FlowCaption_Open.cpp (0x801b85dc) ==== */
C_REGION_END
extern "C"{
extern Sprite *g_flowCaptionSprite;
extern int g_flowCaptionTimer;
extern int g_flowCaptionKind;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
extern short g_flowCaptionParam;
int FlowCaption_Open(int kind, unsigned char alt, short param);
}
int FlowCaption_Open(int kind, unsigned char alt, short param) {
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
        Sprite_SetAnimParam(s, 0x1D3E, param);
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
C_REGION_BEGIN

/* ==== game/FlowCaption_Decide.c (0x801b8540) ==== */
extern "C" {
extern struct Sprite *g_flowCaptionSprite;
extern int g_flowCaptionTimer;
extern int g_flowCaptionKind;
extern signed char g_flowCaptionState;
int FlowCaption_Decide(short value) {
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
        Sprite_SetupAnim((struct Sprite *)sprite, 0x1A, 0, 0);
        Sprite_SetAnimParam(g_flowCaptionSprite, 0x1D3E, value);
        SpriteAnim_Preload(g_flowCaptionSprite);
    }
    return 1;
}

/* ==== game/FlowCaption_SetValue.c (0x801b84b4) ==== */
extern struct Sprite *g_flowCaptionSprite;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
int FlowCaption_SetValue(short value) {
    void *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != 1) {
        return 0;
    }
    Sprite_SetupAnim((struct Sprite *)sprite, 0x167, 0, 0);
    Sprite_SetAnimParam(g_flowCaptionSprite, 0x1D3E, value);
    SpriteAnim_Preload(g_flowCaptionSprite);
    SpriteAnim_SetFlag(g_flowCaptionSprite, 1);
    return 1;
}

/* ==== game/FlowCaption_Exit.c (0x801b8434) ==== */
extern struct Sprite *g_flowCaptionSprite;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
int FlowCaption_Exit(void) {
    void *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != 3) {
        return 0;
    }
    if (g_flowCaptionAlt) {
        Sprite_SetupAnim((struct Sprite *)sprite, 0x39, 1, 0);
    } else {
        Sprite_SetupAnim((struct Sprite *)sprite, 0x37, 1, 0);
    }
    g_flowCaptionState = 4;
    return 1;
}

/* ==== game/FlowCaption_Close.c (0x801b8398) ==== */
extern struct Sprite *g_flowCaptionSprite;
extern signed char g_flowCaptionState;
extern unsigned char g_flowCaptionAlt;
int FlowCaption_Close(short value) {
    void *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState <= 1) {
        Sprite_SetupAnim((struct Sprite *)sprite, 0x1B, 0, 0);
        Sprite_SetAnimParam(g_flowCaptionSprite, 0x1D3E, value);
        SpriteAnim_Preload(g_flowCaptionSprite);
    } else {
        Sprite_SetupAnim((struct Sprite *)sprite, 0x13, 1, 0);
    }
    g_flowCaptionState = 4;
    return 1;
}

/* ==== game/InitBGM.c (0x801b833c) ==== */
extern unsigned char g_flowBgmStarted;

int InitBGM(void) {
    if (g_flowBgmStarted != 0) {
        return 0;
    }
    clStream_StopAll();
    ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
    clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
    g_flowBgmStarted = 1;
    return 1;
}

/* ==== game/FlowTimer_Set.c (0x801b8154) ==== */
extern signed char g_flowTimerBeepsLeft, g_flowTimerDigitStyle, g_flowTimerRingStyle, g_flowTimerSecond;
extern float g_flowTimerShown, g_flowTimerValue;

int FlowTimer_Set(float value) {
    unsigned char crossed;
    if (100.0f <= value) return 0;
    if (value < 0.0f || 7.0f < value) g_flowTimerBeepsLeft = 6;
    if (value < 0.0f) {
        g_flowTimerDigitStyle = -1;
        g_flowTimerRingStyle = -1;
        g_flowTimerSecond = -1;
        g_flowTimerShown = (-1.0f);
        g_flowTimerValue = (-1.0f);
        return 1;
    }
    crossed = 0;
    switch (g_flowTimerBeepsLeft) {
    case 6:
        if (6.0f >= value && value >= 5.9f) crossed = 1;
        break;
    case 5:
        if (5.0f >= value && value >= 4.9f) crossed = 1;
        break;
    case 4:
        if (4.0f >= value && value >= 3.9f) crossed = 1;
        break;
    case 3:
        if (3.0f >= value && value >= 2.9f) crossed = 1;
        break;
    case 2:
        if (2.0f >= value && value >= 1.9f) crossed = 1;
        break;
    case 1:
        if (1.0f >= value && value >= 0.9f) crossed = 1;
        break;
    }
    if (crossed) {
        SoundMgr_Play(3);
        --g_flowTimerBeepsLeft;
    }
    g_flowTimerValue = value;
    return 1;
}

/* ==== game/FlowTimer_UpdateDigits.c (0x801b7ef8) ==== */
typedef struct CountdownSprites {
    void *digits[3];
    void *transitions[4];
    unsigned short *glyphs[5];
} CountdownSprites;
extern signed char g_flowTimerDigitStyle, g_flowTimerRingStyle, g_flowTimerSecond;
extern float g_flowTimerShown, g_flowTimerValue;
extern double modf(double, double *);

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
        } else if ((float)digit >= 6.0f) {
            g_flowTimerDigitStyle = 1;
            *g_flowTimerDigitParams[2] = 0x1842 + digit % 10;
        } else {
            g_flowTimerDigitStyle = 2;
            *g_flowTimerDigitParams[4] = 0x184C + digit % 10;
        }
        phase = modf(g_flowTimerValue, &integral);
        if ((signed char)integral != g_flowTimerSecond) {
            if ((signed char)integral >= 6) {
                if (g_flowTimerSecond < -1)
                    g_flowTimerRingStyle = 0;
                else
                    g_flowTimerRingStyle = 1;
            } else {
                if (g_flowTimerSecond >= 6)
                    g_flowTimerRingStyle = 2;
                else
                    g_flowTimerRingStyle = 3;
            }
            g_flowTimerSecond = (signed char)integral;
        }
        phase = 1.0 - phase;
        Sprite_SetAnimTime(g_flowTimerDigitSprites[g_flowTimerDigitStyle], (float)phase);
        Sprite_SetAnimTime(g_flowTimerRingSprites[g_flowTimerRingStyle], (float)phase);
        g_flowTimerShown = g_flowTimerValue;
    }
    return 1;
}

} /* extern "C" */

C_REGION_END

#include "game/SpritePairOwner.h"

extern "C" {
extern Sprite *g_flowCoinSprite;
extern int g_flowCoinPlayer;
extern short *g_flowCoinTensDigit, *g_flowCoinUnitsDigit, *g_flowCostTensDigit, *g_flowCostUnitsDigit;
int CreditMgr_GetCoinsPerCredit(int);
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
        SetPosition(g_flowCoinSprite, 560.0f, 453.0f);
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

extern "C" {

void PlaySelectChangeSE(void) {
    SoundMgr_Play(5);
}


void PlayCursorMoveSE(void) {
    SoundMgr_Play(6);
}


void PlayDecideSE(void) {
    SoundMgr_Play(8);
}


void PlayKeyPressSE(void) {
    SoundMgr_Play(9);
}


void PlayNameDecideSE(void) {
    SoundMgr_Play(8);
}

/* Plays the course-name voice for a course index. */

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
} /* extern "C" */
