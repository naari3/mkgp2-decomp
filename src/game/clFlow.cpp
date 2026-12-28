/*
 * 0x801B7B04..0x801BA1A4: clFlow, the menu flow, and clFlowProcess, the base
 * of the menu steps. One TU (the data puts the course tables, clFlow's table,
 * the jump tables and clFlowProcess's table in that order). -inline deferred,
 * so the functions are in reverse address order; the ==== markers give each
 * function's address.
 */
#include "game/sprite/Sprite.h"
#include "game/clGame.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"
#include "game/types/PlayerData.h"
#include "game/types/clButtonLamp.h"
/* Made from 18 units by tools/merge_tus.py (they held .text
 * 0x801B7EF8..0x801BA034). */
/* ==== .bss pool: countdown sprites, used through the section anchor by FlowTimer_UpdateDigits and __ct__6clFlowFv ==== */
/* defined in C++ mode: a C++ TU lays .bss out in definition order, a C TU in first-use order */
#include "game/types/size_t.h"
#include "game/types/Sprite.h"
extern "C" {
Sprite *g_flowTimerDigitSprites[3];
Sprite *g_flowTimerRingSprites[4];
short *g_flowTimerDigitParams[5];
}
extern "C" {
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
    { CUP_YI, 0, 0, 0x1B4F, 0x1B4F, 0x1729 },
    { CUP_YI, 1, 0, 0x1B4F, 0x1B4F, 0x1729 },
    { CUP_MR, 0, 0, 0x1B4F, 0x1B4F, 0x172A },
    { CUP_MR, 1, 0, 0x1B4F, 0x1B4F, 0x172A },
    { CUP_DN, 0, 0, 0x1B4F, 0x1B4F, 0x172B },
    { CUP_DN, 1, 0, 0x1B4F, 0x1B4F, 0x172B },
    { CUP_DK, 0, 0, 0x1B4F, 0x1B4F, 0x172C },
    { CUP_DK, 1, 0, 0x1B4F, 0x1B4F, 0x172C },
    { CUP_WC, 0, 0, 0x1B4F, 0x1B4F, 0x172D },
    { CUP_WC, 1, 0, 0x1B4F, 0x1B4F, 0x172D },
    { CUP_PC, 0, 0, 0x1B4F, 0x1B4F, 0x172E },
    { CUP_PC, 1, 0, 0x1B4F, 0x1B4F, 0x172E },
    { CUP_KP, 0, 0, 0x1B4F, 0x1B4F, 0x172F },
    { CUP_KP, 1, 0, 0x1B4F, 0x1B4F, 0x172F },
    { CUP_RB, 0, 0, 0x1B4F, 0x1B4F, 0x1730 },
    { CUP_RB, 1, 0, 0x1B4F, 0x1B4F, 0x1730 }
};

#include "game/types/clJobRunner.h"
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
extern "C" struct clJobRunner *clFlow_Create(void) {
    return new clFlow;
}

extern "C" {

extern CourseSelectEntry g_courseSelectEntries[];
extern CupCourseEntry g_cupCourseEntries[][8];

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

}

/* ==== clFlow::clFlow (0x801B9928) ==== */
#include "game/types/operator_new.h"
#include "game/types/MenuMode.h"
#include "game/ItemSelectChildSprite.h"
extern "C"{
#include "game/clMnSystem.h"
#include "game/clYokome.h"
#include "game/CupRoundTable.h"
#include "game/DisplayBuffer.h"
#include "game/AIItemSlot.h"
/* the int views SpritePairOwner.h and ItemAliasSprite.h already give here */
#include "game/SpriteHandle.h"
#include "game/clRom.h"
#include "game/clJobRunner.h"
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
/* size-only stand-in for clFlowGpPlease.cpp's class (see the note above) */
struct clFlowGpPlease : clFlowProcess { char state[0x1c - 4]; clFlowGpPlease(); int Update(); void Draw(); };
#include "game/types/clFlowTaPlease.h"
struct clFlowBtPlease : clFlowProcess { char state[0x3c - 4]; clFlowBtPlease(); int Update(); void Draw(); };

extern "C"{
#include "game/StrPcbDevice.h"
extern "C" { extern Sprite *g_flowTimerDigitSprites[3]; extern Sprite *g_flowTimerRingSprites[4]; extern short *g_flowTimerDigitParams[5]; }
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
#include "game/BootDispatcher.h"
#include "game/PCBCheck.h"
int FlowTimer_Set(float);
#include "game/PlayerDataCard.h"
void FlowCoinDisplay_Show(int);
}

inline void CourseEnsureInput() {
    if (((teSingleton<clMenuInput>::ms_instance) == 0 ? 0 : (teSingleton<clMenuInput>::ms_instance)) == 0) {
        new clMenuInput;
    }
    StrPcb_GetInstance()->ForceRunNeutral();
    StrPcb_GetInstance()->ResetCommandsNeutral(1);
}
clFlow::clFlow() {
    Frame_SetClearColor(0, 0, 0, 0);
    delete teSingleton<clMenuInput>::ms_instance;
    teSingleton<clMenuInput>::ms_instance = 0;
    clButtonLamp::Destroy();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    ProcessSystemTick(0);
    PcbSlot_ResetScratchAreas();
    CommBroadcast_ClearTable();
    SyncSlot_Reset();
    PreloadResource(RES_JOU_CAPTION_CANCEL);
    PreloadResource(RES_JOU_CAPTION_CANCEL_WIDE);
    PreloadResource(RES_JOU_CAPTION_BACK);
    PreloadResource(RES_JOU_CAPTION_PAGE);
    PreloadResource(RES_JOU_CAPTION_SKIP);
    PreloadResource(RES_JOU_CAPTION_ERASE);
    PreloadResource(RES_JOU_CAPTION_OK);
    PreloadResource(RES_JOU_CAPTION_SELECT);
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
    FlowTimer_Set(-1.0f);
    g_flowTimerDigitSprites[0] = new Sprite(0xA2, 1, 0);
    g_flowTimerDigitSprites[1] = new Sprite(0xA1, 1, 0);
    g_flowTimerDigitSprites[2] = new Sprite(0xA0, 1, 0);
    g_flowTimerDigitParams[0] = g_flowTimerDigitSprites[0]->FindParam(0x1842);
    g_flowTimerDigitParams[1] = g_flowTimerDigitSprites[0]->FindParam(0x1843);
    g_flowTimerDigitParams[2] = g_flowTimerDigitSprites[1]->FindParam(0x1842);
    g_flowTimerDigitParams[4] = g_flowTimerDigitSprites[2]->FindParam(0x184C);
    g_flowTimerRingSprites[0] = new Sprite(0xA6, 1, 0);
    g_flowTimerRingSprites[1] = new Sprite(0xA5, 1, 0);
    g_flowTimerRingSprites[2] = new Sprite(0xA4, 1, 0);
    g_flowTimerRingSprites[3] = new Sprite(0xA3, 1, 0);
    {
        int i;
        for (i = 0; i < 3; i++) g_flowTimerDigitSprites[i]->SetPos(584.0f, 64.0f);
        for (i = 0; i < 4; i++) g_flowTimerRingSprites[i]->SetPos(584.0f, 56.0f);
    }
    g_flowHintSpriteA = new Sprite(0x74, 1, 346.0f, 454.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    g_flowHintSpriteB = new Sprite(0x4A, 1, 192.0f, 450.0f, 1.0f, 1.0f, 0.0f, 0.0f);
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
    clButtonLamp::GetInstance()->SetEnabled(1);
    clButtonLamp::GetInstance()->SetStatus(1);
}

/* ==== clFlow::~clFlow (0x801B9740) ==== */
extern "C"{
extern Sprite *g_flowTimerDigitSprites[3];
extern Sprite *g_flowTimerRingSprites[4];
}
clFlow::~clFlow() {
    ReleaseResource(RES_JOU_CAPTION_CANCEL);
    ReleaseResource(RES_JOU_CAPTION_CANCEL_WIDE);
    ReleaseResource(RES_JOU_CAPTION_BACK);
    ReleaseResource(RES_JOU_CAPTION_PAGE);
    ReleaseResource(RES_JOU_CAPTION_SKIP);
    ReleaseResource(RES_JOU_CAPTION_ERASE);
    ReleaseResource(RES_JOU_CAPTION_OK);
    ReleaseResource(RES_JOU_CAPTION_SELECT);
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
    delete teSingleton<clMenuInput>::ms_instance;
    teSingleton<clMenuInput>::ms_instance = 0;
    clButtonLamp::Destroy();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}

/* ==== clFlow::Update (0x801B8EC0) ==== */
#include "game/SpritePairOwner.h"
extern "C"{
extern signed char g_flowTimerDigitStyle, g_flowTimerRingStyle;
#include "game/SpriteBrowser_private.h"
}
extern "C"{
/* types/CoinInput.h defines it inline; the flow calls it out of line */
void CGameCoin_ProcessInput(clMenuInput *s);
#include "game/CardSession.h"
#include <dolphin/gx/GXManage.h>

int FlowTimer_UpdateDigits();
#include "game/CreditMgr.h"
extern int g_flowCaptionKind, g_flowCoinPlayer;
extern short g_flowCaptionParam;
extern short *g_flowCoinTensDigit, *g_flowCoinUnitsDigit, *g_flowCostTensDigit, *g_flowCostUnitsDigit;
}

int clFlow::Update() {
    if (finished) return 4;
    if (teSingleton<clMenuInput>::GetInstance()) CGameCoin_ProcessInput(teSingleton<clMenuInput>::GetInstance());
    SprSlot_ClearAll();
    CardSession_Step();
    clButtonLamp::GetInstance()->Update();
    int next = -1;
    if (child) next = child->Update();
    if (next != -1) {
        GXDrawDone();
        delete child;
        child = 0;
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        switch (next) {
        case FLOW_TITLE:
            child = new clFlowTitle;
            break;
        case FLOW_ENTRY:
            child = new clFlowEntry;
            break;
        case FLOW_FIGURE:
            child = new clFlowFigure;
            break;
        case FLOW_ENTRY_BT:
            child = new clFlowEntryBT;
            break;
        case FLOW_FIGURE_BT:
            child = new clFlowFigureBT;
            break;
        case FLOW_CARD:
            child = new clFlowCard;
            break;
        case FLOW_CLASS:
            child = new clFlowClass;
            break;
        case FLOW_CHARA:
            child = new clFlowChara;
            break;
        case FLOW_KART:
            child = new clFlowKart;
            break;
        case FLOW_NAMCAM:
            child = new clFlowNamcam;
            break;
        case FLOW_CUP:
            child = new clFlowCup;
            break;
        case FLOW_ROUND:
            child = new clFlowRound;
            break;
        case FLOW_COURSE:
            child = new clFlowCourse;
            break;
        case FLOW_COURSE_BT:
            child = new clFlowCourse;
            break;
        case FLOW_ROULETTE:
            child = new clFlowRoulette;
            break;
        case FLOW_ITEM:
            child = new clFlowItem;
            break;
        case FLOW_GP_PLEASE:
            child = new clFlowGpPlease;
            break;
        case FLOW_TA_PLEASE:
            child = new clFlowTaPlease;
            break;
        case FLOW_BT_PLEASE:
            child = new clFlowBtPlease;
            break;
        case FLOW_FINISHED: finished = 1; break;
        case 0:
        case 1:
        default: break;
        }
    }
    if (g_flowBannerState != -1) {
        if (g_flowBgSprite) g_flowBgSprite->AdvanceAnim(0.0165f);
        if (g_flowBannerSprite) {
            if (g_flowBannerState == 0) {
                if (!g_flowBannerSprite->AdvanceAnim(0.0165f)) {
                    g_flowBannerSprite->SetupAnim(0x4C, 1, 0);
                    g_flowBannerSprite->SetFlag(1);
                    ++g_flowBannerState;
                }
            } else if (g_flowBannerState == 1)
                g_flowBannerSprite->AdvanceAnim(0.0165f);
        }
    }
    if (g_flowGuideSprite) {
        unsigned char active = g_flowGuideSprite->AdvanceAnim(0.0165f);
        if (g_flowGuideState == 0 && !active) {
            g_flowGuideSprite->SetupAnim(0x1DD, 0, 0);
            g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, (short)g_flowGuideMsgId);
            g_flowGuideSprite->Preload();
            Sprite *sprite = g_flowGuideSprite;
            sprite->x = -26.0f;
            sprite->y = 45.0f;
            g_flowGuideSprite->SetFlag(1);
            ++g_flowGuideState;
        }
        if (g_flowGuideState == 2 && !active) {
            delete g_flowGuideSprite;
            g_flowGuideSprite = 0;
            g_flowGuideState = 0;
        }
    }
    if (g_flowCaptionSprite) {
        unsigned char active = g_flowCaptionSprite->AdvanceAnim(0.0165f);
        if (g_flowCaptionState == 0 && !active) {
            if (g_flowCaptionKind == 13) {
                g_flowCaptionSprite->SetupAnim(0x167, 1, 0);
                g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, g_flowCaptionParam);
            }
            if (g_flowCaptionKind == 21) {
                if (g_flowCaptionAlt)
                    g_flowCaptionSprite->SetupAnim(0x18E, 1, 0);
                else
                    g_flowCaptionSprite->SetupAnim(0x184, 1, 0);
            }
            g_flowCaptionSprite->SetFlag(1);
            ++g_flowCaptionState;
        }
        if (g_flowCaptionState == 2) {
            ++g_flowCaptionTimer;
            if (g_flowCaptionKind == 13 && !active) {
                g_flowCaptionSprite->SetupAnim(0x150, 1, 0);
                Sprite *sprite = g_flowCaptionSprite;
                sprite->x = 320.0f;
                sprite->y = 265.0f;
                g_flowCaptionSprite->SetFlag(1);
            }
            if (g_flowCaptionKind == 21) {
                int frame = g_flowCaptionTimer;
                float scale;
                float y;
                y = 1.8f * (float)frame;
                scale = 0.01f * (float)frame;
                g_flowCaptionSprite->y = 210.0f + y;
                g_flowCaptionSprite->scaleY = 1.0f + scale;
                if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
            }
            if (g_flowCaptionKind == 27) {
                g_flowCaptionSprite->scaleY = 0.11f * (float)g_flowCaptionTimer;
                if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
            }
        }
        if (g_flowCaptionState == 4 && !active) {
            delete g_flowCaptionSprite;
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
        if (g_flowHintSpriteA) g_flowHintSpriteA->AdvanceAnim(0.0165f);
        if (g_flowHintSpriteB) g_flowHintSpriteB->AdvanceAnim(0.0165f);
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

/* ==== clFlow::Draw (0x801B8BD8) ==== */
void clFlow::Draw() {
    if (g_flowBgSprite) g_flowBgSprite->Draw();
    if (g_flowBannerSprite) g_flowBannerSprite->Draw();
    if (g_flowGuideSprite) g_flowGuideSprite->Draw();
    if (g_flowCaptionSprite) g_flowCaptionSprite->Draw();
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
    if (g_flowTimerRingStyle != -1 && g_flowTimerRingSprites[g_flowTimerRingStyle]) g_flowTimerRingSprites[g_flowTimerRingStyle]->Draw();
    if (g_flowTimerDigitStyle != -1 && g_flowTimerDigitSprites[g_flowTimerDigitStyle]) g_flowTimerDigitSprites[g_flowTimerDigitStyle]->Draw();
    if (g_flowCoinSprite) g_flowCoinSprite->Draw();
    if (g_flowHintAlpha > 0.0f) {
        if (g_flowHintSpriteA) {
            g_flowHintSpriteA->alpha = g_flowHintAlpha;
            g_flowHintSpriteA->Draw();
        }
        if (g_flowHintSpriteB) {
            g_flowHintSpriteB->alpha = g_flowHintAlpha;
            g_flowHintSpriteB->Draw();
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

/* ==== SetupBgSprites (0x801B8A80) ==== */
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
        delete g_flowBgSprite;
        delete g_flowBannerSprite;
        g_flowBannerState = -1;
        g_flowBgSprite = 0;
        g_flowBannerSprite = 0;
    }
    return 1;
}

/* ==== FlowModeBanner_SetAnim (0x801B89C8) ==== */
extern "C" {
int FlowModeBanner_SetAnim(unsigned char flag) {
    Sprite *sprite = g_flowBannerSprite;
    if (sprite == 0) {
        return 0;
    }
    if (flag) {
        sprite->SetupAnim(0x1E2, 1, 0);
    } else {
        switch (g_gameMode) {
        case GAMEMODE_TA:
            g_flowBgSprite->SetupAnim(0x199, 1, 0);
            break;
        case GAMEMODE_VS:
            g_flowBgSprite->SetupAnim(0x198, 1, 0);
            break;
        case GAMEMODE_GP:
        default:
            g_flowBgSprite->SetupAnim(0x197, 1, 0);
            break;
        }
    }
    return 1;
}
} /* extern "C" */

/* ==== FlowGuide_Open (0x801B8918) ==== */
static inline void SpriteObj_SetPos(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}
extern "C" int FlowGuide_Open(int value) {
    if (!g_flowActive) {
        return 0;
    }
    delete g_flowGuideSprite;
    g_flowGuideMsgId = value;
    g_flowGuideSprite = new Sprite(0xC8, 0, 0);
    g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, value);
    g_flowGuideSprite->Preload();
    SpriteObj_SetPos(g_flowGuideSprite, -26.0f, 45.0f);
    g_flowGuideState = 0;
    return 1;
}

/* ==== FlowGuide_SetText (0x801B8874) ==== */
extern "C" {
#include "game/types/operator_new.h"
int FlowGuide_SetText(int value) {
    struct Sprite *sprite = g_flowGuideSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowGuideState != 1) {
        return 0;
    }
    g_flowGuideMsgId = value;
    sprite->SetupAnim(0x1DD, 0, 0);
    g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, (short)value);
    g_flowGuideSprite->Preload();
    SpriteObj_SetPos(g_flowGuideSprite, -26.0f, 45.0f);
    g_flowGuideSprite->SetFlag(1);
    return 1;
}
} /* extern "C" */

/* ==== FlowGuide_Close (0x801B87D8) ==== */
extern "C" {
int FlowGuide_Close(void) {
    struct Sprite *sprite = g_flowGuideSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowGuideState != 1) {
        return 0;
    }
    sprite->SetupAnim(0xC7, 0, 0);
    g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, (short)g_flowGuideMsgId);
    g_flowGuideSprite->Preload();
    SpriteObj_SetPos(g_flowGuideSprite, -26.0f, 45.0f);
    g_flowGuideSprite->SetFlag(0);
    g_flowGuideState = 2;
    return 1;
}

/* ==== FlowGuide_IsActive (0x801B87B0) ==== */
unsigned char FlowGuide_IsActive(void) {
    if (g_flowGuideSprite != 0) {
        return 1;
    }
    return g_flowGuideState != 0;
}
} /* extern "C" */

/* ==== FlowCaption_Open (0x801B85DC) ==== */
extern "C"{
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
        g_flowCaptionSprite->SetFlag(1);
        g_flowCaptionState = 2;
        return 1;
    }
    if (kind == 0xD) {
        Sprite *s = new Sprite(0x1C, 1, 0);
        g_flowCaptionSprite = s;
        s->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, param);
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

/* ==== FlowCaption_Decide (0x801B8540) ==== */
extern "C" {
int FlowCaption_Decide(short value) {
    Sprite *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != 1) {
        return 0;
    }
    g_flowCaptionTimer = 0;
    g_flowCaptionState = 2;
    if (g_flowCaptionKind == 0xD) {
        sprite->SetupAnim(0x1A, 0, 0);
        g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, value);
        g_flowCaptionSprite->Preload();
    }
    return 1;
}

/* ==== FlowCaption_SetValue (0x801B84B4) ==== */
int FlowCaption_SetValue(short value) {
    Sprite *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != 1) {
        return 0;
    }
    sprite->SetupAnim(0x167, 0, 0);
    g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, value);
    g_flowCaptionSprite->Preload();
    g_flowCaptionSprite->SetFlag(1);
    return 1;
}

/* ==== FlowCaption_Exit (0x801B8434) ==== */
int FlowCaption_Exit(void) {
    Sprite *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != 3) {
        return 0;
    }
    if (g_flowCaptionAlt) {
        sprite->SetupAnim(0x39, 1, 0);
    } else {
        sprite->SetupAnim(0x37, 1, 0);
    }
    g_flowCaptionState = 4;
    return 1;
}

/* ==== FlowCaption_Close (0x801B8398) ==== */
int FlowCaption_Close(short value) {
    Sprite *sprite = g_flowCaptionSprite;
    if (sprite == 0) {
        return 0;
    }
    if (g_flowCaptionState <= 1) {
        sprite->SetupAnim(0x1B, 0, 0);
        g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, value);
        g_flowCaptionSprite->Preload();
    } else {
        sprite->SetupAnim(0x13, 1, 0);
    }
    g_flowCaptionState = 4;
    return 1;
}

/* ==== InitBGM (0x801B833C) ==== */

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

/* ==== FlowTimer_Set (0x801B8154) ==== */
extern signed char g_flowTimerBeepsLeft, g_flowTimerSecond;
extern float g_flowTimerShown, g_flowTimerValue;

int FlowTimer_Set(float value) {
    unsigned char crossed;
    if (100.0f <= value) return 0;
    if (value < 0.0f || 7.0f < value) g_flowTimerBeepsLeft = 6;
    if (value < 0.0f) {
        g_flowTimerDigitStyle = -1;
        g_flowTimerRingStyle = -1;
        g_flowTimerSecond = -1;
        g_flowTimerShown = -1.0f;
        g_flowTimerValue = -1.0f;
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

/* ==== FlowTimer_UpdateDigits (0x801B7EF8) ==== */
/* not <math.h>: MWCC takes it, but the host build's <math.h> then rejects
 * the modf call below (tried) */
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
        g_flowTimerDigitSprites[g_flowTimerDigitStyle]->SetAnimTime((float)phase);
        g_flowTimerRingSprites[g_flowTimerRingStyle]->SetAnimTime((float)phase);
        g_flowTimerShown = g_flowTimerValue;
    }
    return 1;
}

} /* extern "C" */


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
        g_flowCoinTensDigit = g_flowCoinSprite->FindParam(0x1D63);
        g_flowCoinUnitsDigit = g_flowCoinSprite->FindParam(0x1D64);
        g_flowCostTensDigit = g_flowCoinSprite->FindParam(0x1D65);
        g_flowCostUnitsDigit = g_flowCoinSprite->FindParam(0x1D66);
        SpriteObj_SetPos(g_flowCoinSprite, 560.0f, 453.0f);
        g_flowCoinSprite->SetFlag(1);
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
            g_flowCoinSprite->SetAnimParam(RES_CREDITS, 0x1D6D);
            *g_flowCoinTensDigit = -1;
            *g_flowCoinUnitsDigit = -1;
            *g_flowCostTensDigit = -1;
            *g_flowCostUnitsDigit = -1;
        }
    } else {
        delete g_flowCoinSprite;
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

/* Says the chosen character's name (clFlowChara passes g_characterId; the
 * parameter stays unsigned, as the switch compares it). Blinky has a Japanese
 * and an English line. */
void PlayCharacterNameVoice(unsigned int chara) {
    int id;

    switch (chara) {
    case CHARA_LUIGI:
        id = 0xEC;
        break;
    case CHARA_WARIO:
        id = 0x101;
        break;
    case CHARA_PEACH:
        id = 0x116;
        break;
    case CHARA_BOWSER:
        id = 0x12B;
        break;
    case CHARA_TOAD:
        id = 0x141;
        break;
    case CHARA_DK:
        id = 0x156;
        break;
    case CHARA_YOSHI:
        id = 0x16B;
        break;
    case CHARA_PACMAN:
        id = 0x180;
        break;
    case CHARA_MSPACMAN:
        id = 0x195;
        break;
    case CHARA_BLINKY:
        if (isEnglishVersion() == 0) {
            id = 0x1AA;
        } else {
            id = 0x1BF;
        }
        break;
    case CHARA_WALUIGI:
        id = 0x1C0;
        break;
    case CHARA_MAMETCH:
        id = 0x1D5;
        break;
    case CHARA_MARIO:
    default:
        id = 0xD7;
        break;
    }
    SoundMgr_Play(id);
}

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
