/*
 * clFlow, the menu flow, and clFlowProcess, the base of the menu steps. One TU
 * (the data puts the course tables, clFlow's table, the jump tables and
 * clFlowProcess's table in that order). -inline deferred, so the functions are
 * in reverse address order.
 */
#include "game/SpriteAnimIds.h"
#include "game/SoundIds.h"
#include "game/clFlow.h"
#include "game/sprite/Sprite.h"
#include "game/sprite/OptionalSprite.h"
#include "game/MenuInputReset.h"
#include "game/clGame.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"
#include "game/PlayerData.h"
#include "game/types/clButtonLamp.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/MenuMode.h"
#include "game/ItemSelectChildSprite.h"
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
#include "game/clFlowItem.h"
#include "game/types/clFlowGpPlease.h"
#include "game/types/clFlowTaPlease.h"
#include "game/types/clFlowBtPlease.h"
#include "game/types/CupCourseEntry.h"
#include "game/types/CourseSelectEntry.h"
#include "game/CupRoundTable.h"
#include "game/SpriteHandle.h"
#include "game/clRom.h"
#include "game/BootDispatcher.h"
#include "game/PCBCheck.h"
#include "game/PlayerDataCard.h"
#include "game/SpriteBrowser.h"
#include "game/CardSession.h"
#include "game/CreditMgr.h"
#include <dolphin/gx/GXManage.h>
#include "game/clJobRunner.h"
#include "game/types/clFlowProcess.h"
#include "game/KeepWithin.h"
/* .bss: the countdown's sprites and their digits' anim params. */
Sprite *g_flowTimerDigitSprites[3];
Sprite *g_flowTimerRingSprites[4];
short *g_flowTimerDigitParams[5];

/* .sdata: reset to -1 when the flow ends (clFlow::~clFlow). */
int g_flowBannerState = FLOWBANNER_NONE;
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
    { CUP_YI, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_YI },
    { CUP_YI, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_YI },
    { CUP_MR, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_MR },
    { CUP_MR, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_MR },
    { CUP_DN, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_DN },
    { CUP_DN, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_DN },
    { CUP_DK, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_DK },
    { CUP_DK, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_DK },
    { CUP_WC, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_WC },
    { CUP_WC, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_WC },
    { CUP_PC, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_PC },
    { CUP_PC, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_PC },
    { CUP_KP, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_KP },
    { CUP_KP, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_KP },
    { CUP_RB, 0, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_RB },
    { CUP_RB, 1, 0, RES_TITLE_COIN_COINS, RES_TITLE_COIN_COINS, RES_CUP_NAME_RB }
};

/* The menu flow: owns the current menu scene (child) and the countdown,
 * coin and fade sprites shared by the menu screens. */
class clFlow : public clJobRunner {
public:
    clFlow();
    virtual int Update();
    void OpenChild(int next);
    virtual void Draw();
    void DrawScreenFade();
    void DrawHint();
    virtual ~clFlow();
    void StopMenuBGM();
    unsigned char finished;
    clFlowProcess *child;
};

clFlowProcess::clFlowProcess() {}
clFlowProcess::~clFlowProcess() {}
struct clJobRunner *clFlow_Create(void) {
    return new clFlow;
}

/* The course entry of round (-1: the current one) of the current cup;
 * an unknown cup counts as the first. */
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
    KeepWithin(idx, 0, 15);
    return &g_courseSelectEntries[idx];
}

void FlowCoinDisplay_Show(int);
/* g_flowGuideState: the guide bar at the top. */
enum FlowGuideState {
    GUIDE_OPENING = 0,
    GUIDE_SHOWN = 1,
    GUIDE_CLOSING = 2
};

/* g_flowCaptionState: the plate of the character, cup and round screens. */
enum FlowCaptionState {
    CAPTION_OPENING = 0,
    CAPTION_SHOWN = 1,
    CAPTION_DECIDED = 2, /* moves on: grows to the next screen's plate */
    CAPTION_WAITING = 3, /* until FlowCaption_Exit */
    CAPTION_CLOSING = 4
};

/* g_flowTimerDigitStyle: the countdown's sprite, -1 for none. */
enum FlowTimerDigitStyle {
    TIMER_TWO_DIGITS = 0,
    TIMER_ONE_DIGIT = 1,
    TIMER_RED_DIGIT = 2 /* below 6 */
};

/* g_flowTimerRingStyle: the ring's sprite, -1 for none. */
enum FlowTimerRingStyle {
    RING_START = 0,
    RING_LOOP = 1,
    RING_LAST5_START = 2,
    RING_LAST5_LOOP = 3
};

/* The flow's zero data, in address order; the continue flags are read by the
 * continue scenes and the HUD. */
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
int FlowTimer_Set(float);

/* Puts the coins inserted and the coins a credit costs on the coin display;
 * a cost of one digit stands in the tens place. */
static inline void ShowCoinCounts(int coinTens, int coinUnits, int costTens, int costUnits) {
    if (coinTens != 0) {
        *g_flowCoinTensDigit = RES_CREDITS_DIGIT_0 + coinTens;
        *g_flowCoinUnitsDigit = RES_CREDITS_DIGIT_0 + coinUnits;
    } else {
        *g_flowCoinTensDigit = -1;
        *g_flowCoinUnitsDigit = RES_CREDITS_DIGIT_0 + coinUnits;
    }
    if (costTens != 0) {
        *g_flowCostTensDigit = RES_CREDITS_DIGIT_0 + costTens;
        *g_flowCostUnitsDigit = RES_CREDITS_DIGIT_0 + costUnits;
    } else {
        *g_flowCostTensDigit = RES_CREDITS_DIGIT_0 + costUnits;
        *g_flowCostUnitsDigit = -1;
    }
}

/* Drops what the scene before left behind: input, button lamps, sprites
 * and archives. */
static inline void ReleaseSceneResources() {
    teSingleton<clMenuInput>::DeleteInstance();
    clButtonLamp::Destroy();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}

/* Loads the captions of the buttons. */
static inline void PreloadCaptions() {
    PreloadResource(RES_JOU_CAPTION_CANCEL);
    PreloadResource(RES_JOU_CAPTION_CANCEL_WIDE);
    PreloadResource(RES_JOU_CAPTION_BACK);
    PreloadResource(RES_JOU_CAPTION_PAGE);
    PreloadResource(RES_JOU_CAPTION_SKIP);
    PreloadResource(RES_JOU_CAPTION_ERASE);
    PreloadResource(RES_JOU_CAPTION_OK);
    PreloadResource(RES_JOU_CAPTION_SELECT);
}

/* Nothing is shown at first: no background, guide, caption, coins or fade. */
static inline void ResetFlowGlobals() {
    g_flowActive = 1;
    g_flowBgmStarted = 0;
    g_flowBannerState = FLOWBANNER_NONE;
    g_flowBgSprite = 0;
    g_flowBannerSprite = 0;
    g_flowGuideSprite = 0;
    g_flowGuideMsgId = 0;
    g_flowGuideState = GUIDE_OPENING;
    g_flowCaptionSprite = 0;
    g_flowCaptionTimer = 0;
    g_flowCaptionState = CAPTION_OPENING;
    g_flowCaptionAlt = 0;
    g_flowCoinSprite = 0;
    g_screenFadeIn = 0;
    g_screenFadeOut = 0;
    g_screenFadeY = 0.0f;
    g_screenFadeLevel = 0;
}

/* The digits and the ring of the menu timer. */
static inline void CreateTimerSprites() {
    g_flowTimerDigitSprites[TIMER_TWO_DIGITS] = new Sprite(SPR_ANI_TIMER_NUMBER_XX, 1, 0);
    g_flowTimerDigitSprites[TIMER_ONE_DIGIT] = new Sprite(SPR_ANI_TIMER_NUMBER_X, 1, 0);
    g_flowTimerDigitSprites[TIMER_RED_DIGIT] = new Sprite(SPR_ANI_TIMER_NUMBER_LAST, 1, 0);
    g_flowTimerDigitParams[0] = g_flowTimerDigitSprites[TIMER_TWO_DIGITS]->FindParam(RES_JOU_DIGIT_0);
    g_flowTimerDigitParams[1] = g_flowTimerDigitSprites[TIMER_TWO_DIGITS]->FindParam(RES_JOU_DIGIT_1);
    g_flowTimerDigitParams[2] = g_flowTimerDigitSprites[TIMER_ONE_DIGIT]->FindParam(RES_JOU_DIGIT_0);
    g_flowTimerDigitParams[4] = g_flowTimerDigitSprites[TIMER_RED_DIGIT]->FindParam(RES_JOU_RED_DIGIT_0);
    g_flowTimerRingSprites[RING_START] = new Sprite(SPR_ANI_TIMER_RING_START, 1, 0);
    g_flowTimerRingSprites[RING_LOOP] = new Sprite(SPR_ANI_TIMER_RING_LOOP, 1, 0);
    g_flowTimerRingSprites[RING_LAST5_START] = new Sprite(SPR_ANI_TIMER_RING_LAST5_START, 1, 0);
    g_flowTimerRingSprites[RING_LAST5_LOOP] = new Sprite(SPR_ANI_TIMER_RING_LAST5_LOOP, 1, 0);
    int i;
    for (i = 0; i < 3; i++) g_flowTimerDigitSprites[i]->SetPos(584.0f, 64.0f);
    for (i = 0; i < 4; i++) g_flowTimerRingSprites[i]->SetPos(584.0f, 56.0f);
}

/* The pedal and wheel of the button hint, hidden at first. */
static inline void CreateHintSprites() {
    g_flowHintSpriteA = new Sprite(SPR_ANI_PEDAL_A, 1, 346.0f, 454.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    g_flowHintSpriteB = new Sprite(SPR_ANI_HANDLE_ROT, 1, 192.0f, 450.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    g_flowHintAlpha = 0.0f;
    g_flowHintFade = 0;
    g_flowHintVariant = 9;
}

/* Starts the menu flow with its first screen: the title, or after a paid
 * continue a later one. A battle guest and a versus player go to the class
 * select, in Grand Prix mode (a guest only when no one else is there), a
 * Grand Prix player to the character select, or, with g_continueAfterGpClear,
 * to the cup select when the cup is cleared and else to the round select. */
clFlow::clFlow() {
    Frame_SetClearColor(0, 0, 0, 0);
    ReleaseSceneResources();
    ProcessSystemTick(0);
    PcbSlot_ResetScratchAreas();
    CommBroadcast_ClearTable();
    SyncSlot_Reset();
    PreloadCaptions();
    ProcessSystemTick(0);
    finished = 0;
    ResetFlowGlobals();
    FlowTimer_Set(-1.0f);
    CreateTimerSprites();
    CreateHintSprites();
    ProcessSystemTick(0);
    if (g_continueChosen) {
        if (g_continueAsBattleGuest) {
            MenuInput_CreateNeutral();
            if (CountPeersWithRole(-1) == 1) {
                SetLocalPcbRole(0);
                g_gameMode = GAMEMODE_GP;
                SetTimerModeEnabled(0);
            }
            child = new clFlowClass;
        } else if (g_gameMode == GAMEMODE_VS) {
            MenuInput_CreateNeutral();
            g_gameMode = GAMEMODE_GP;
            child = new clFlowClass;
        } else if (g_continueAfterGpClear) {
            MenuInput_CreateNeutral();
            if (PlayerData_IsCurrentCupStageCleared(&g_playerData))
                child = new clFlowCup;
            else
                child = new clFlowRound;
        } else {
            MenuInput_CreateNeutral();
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

/* Ends the menu music. */
inline void clFlow::StopMenuBGM() {
    if (g_flowBgmStarted) {
        if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
            clSound::stopStream(BGM_SYS_SLT);
        }
        clSound::stopAllStreams();
        g_flowBgmStarted = 0;
    }
}

/* Releases the caption images and every sprite the screens share: coin
 * display, background, banner, guide, caption, hints and timer. */
clFlow::~clFlow() {
    ReleaseResource(RES_JOU_CAPTION_CANCEL);
    ReleaseResource(RES_JOU_CAPTION_CANCEL_WIDE);
    ReleaseResource(RES_JOU_CAPTION_BACK);
    ReleaseResource(RES_JOU_CAPTION_PAGE);
    ReleaseResource(RES_JOU_CAPTION_SKIP);
    ReleaseResource(RES_JOU_CAPTION_ERASE);
    ReleaseResource(RES_JOU_CAPTION_OK);
    ReleaseResource(RES_JOU_CAPTION_SELECT);
    StopMenuBGM();
    FlowCoinDisplay_Show(-1);
    delete g_flowCoinSprite;
    delete g_flowBgSprite;
    delete g_flowBannerSprite;
    delete g_flowGuideSprite;
    delete g_flowCaptionSprite;
    g_flowCoinSprite = 0;
    g_flowBannerState = FLOWBANNER_NONE;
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
    ReleaseSceneResources();
}

int FlowTimer_UpdateDigits();

/* Puts the guide text in its place at the top, once it has slid in. */
static inline void ShowGuideText(int &msgId) {
    g_flowGuideSprite->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 0, 0);
    g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, msgId);
    g_flowGuideSprite->Preload();
    g_flowGuideSprite->SetPos(-26.0f, 45.0f);
    g_flowGuideSprite->SetLoop(1);
}

/* The strip at the top opens, then loops. */
static inline void TickBanner() {
    if (g_flowBannerState != FLOWBANNER_NONE) {
        AdvanceSprite(g_flowBgSprite);
        if (g_flowBannerSprite) {
            if (g_flowBannerState == FLOWBANNER_OPENING) {
                if (!g_flowBannerSprite->AdvanceAnim(0.0165f)) {
                    g_flowBannerSprite->SetupAnim(SPR_ANI_HBG_002, 1, 0);
                    g_flowBannerSprite->SetLoop(1);
                    ++g_flowBannerState;
                }
            } else if (g_flowBannerState == FLOWBANNER_SHOWN)
                g_flowBannerSprite->AdvanceAnim(0.0165f);
        }
    }
}

/* The help text below: its text comes when it has opened. */
static inline void TickGuide() {
    if (g_flowGuideSprite) {
        unsigned char active = g_flowGuideSprite->AdvanceAnim(0.0165f);
        if (g_flowGuideState == GUIDE_OPENING && !active) {
            ShowGuideText(g_flowGuideMsgId);
            ++g_flowGuideState;
        }
        if (g_flowGuideState == GUIDE_CLOSING && !active) {
            delete g_flowGuideSprite;
            g_flowGuideSprite = 0;
            g_flowGuideState = GUIDE_OPENING;
        }
    }
}

/* The chosen driver's plate, or the cup's and the round's as they stretch. */
static inline void TickDecidedCaption(unsigned char active) {
    ++g_flowCaptionTimer;
    if (g_flowCaptionKind == FLOW_CHARA && !active) {
        g_flowCaptionSprite->SetupAnim(SPR_TAB_BLUE_PLATE_03, 1, 0);
        g_flowCaptionSprite->SetPos(320.0f, 265.0f);
        g_flowCaptionSprite->SetLoop(1);
    }
    if (g_flowCaptionKind == FLOW_CUP) {
        int frame = g_flowCaptionTimer;
        float y = 1.8f * (float)frame;
        float scale = 0.01f * (float)frame;
        g_flowCaptionSprite->y = 210.0f + y;
        g_flowCaptionSprite->scaleY = 1.0f + scale;
        if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
    }
    if (g_flowCaptionKind == FLOW_ROUND) {
        g_flowCaptionSprite->scaleY = 0.11f * (float)g_flowCaptionTimer;
        if (g_flowCaptionTimer >= 10) ++g_flowCaptionState;
    }
}

/* The opening animation is over: the caption's loop. */
static inline void LoopCaption() {
    if (g_flowCaptionKind == FLOW_CHARA) {
        g_flowCaptionSprite->SetupAnim(SPR_TAB_CHARASEL_BASE, 1, 0);
        g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, g_flowCaptionParam);
    }
    if (g_flowCaptionKind == FLOW_CUP) {
        if (g_flowCaptionAlt)
            g_flowCaptionSprite->SetupAnim(SPR_TAB_CUPSEL_UBG, 1, 0);
        else
            g_flowCaptionSprite->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
    }
    g_flowCaptionSprite->SetLoop(1);
}

/* What was chosen last (driver, cup, round), kept on screen by the next
 * panel. */
static inline void TickCaption() {
    if (g_flowCaptionSprite) {
        unsigned char active = g_flowCaptionSprite->AdvanceAnim(0.0165f);
        if (g_flowCaptionState == CAPTION_OPENING && !active) {
            LoopCaption();
            ++g_flowCaptionState;
        }
        if (g_flowCaptionState == CAPTION_DECIDED) {
            TickDecidedCaption(active);
        }
        if (g_flowCaptionState == CAPTION_CLOSING && !active) {
            delete g_flowCaptionSprite;
            g_flowCaptionSprite = 0;
            g_flowCaptionTimer = 0;
            g_flowCaptionState = CAPTION_OPENING;
        }
    }
}

/* Fades the button hint in or out and runs its two sprites. */
static inline void TickHint() {
    if (g_flowHintFade > 0) {
        g_flowHintAlpha += 1.0 / 8.0;
        if (g_flowHintAlpha >= 1.0f) {
            g_flowHintAlpha = 1.0f;
            g_flowHintFade = 0;
        }
    }
    if (g_flowHintFade < 0) {
        g_flowHintAlpha -= 1.0 / 12.0;
        if (g_flowHintAlpha <= 0.0f) {
            g_flowHintAlpha = 0.0f;
            g_flowHintFade = 0;
        }
    }
    if (g_flowHintAlpha > 0.0f) {
        AdvanceSprite(g_flowHintSpriteA);
        AdvanceSprite(g_flowHintSpriteB);
    }
}

/* The level goes from 0 to 5 on the way in and back on the way out. */
static inline void TickScreenFade() {
    if (g_screenFadeIn) {
        if (g_screenFadeLevel < 5) ++g_screenFadeLevel;
    }
    if (g_screenFadeOut) {
        if (g_screenFadeLevel > 0) --g_screenFadeLevel;
        if (g_screenFadeLevel == 0) g_screenFadeOut = 0;
    }
}

/* The screen that was asked for replaces the current one. */
inline void clFlow::OpenChild(int next) {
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
}

/* One frame of the menu flow: coin input, the card session and the button
 * lamp, then the current step (child). When the step returns the id of the
 * next one (FLOW_*), deletes it, frees the sprites and loaded files, and
 * makes the next step; FLOW_FINISHED ends the flow. Then the shared parts the
 * steps leave running: the background banner, the guide and caption sprites,
 * the countdown digits, the coin and credit counts and the hint's fade.
 * Returns SCENE_GAME_MAIN (the race) once finished, else FLOWJUMP_STAY. */
int clFlow::Update() {
    if (finished) return SCENE_GAME_MAIN;
    if (teSingleton<clMenuInput>::GetInstance()) teSingleton<clMenuInput>::GetInstance()->ProcessInput();
    SprSlot_ClearAll();
    CardSession_Step();
    clButtonLamp::GetInstance()->Update();
    int next = -1;
    if (child) next = child->Update();
    OpenChild(next);
    TickBanner();
    TickGuide();
    TickCaption();
    FlowTimer_UpdateDigits();
    if (g_flowCoinSprite) {
        int coins = CreditMgr_GetCoinCount(0, g_flowCoinPlayer);
        int cost = CreditMgr_GetCoinsPerStart(g_flowCoinPlayer);
        int coinTens = coins / 10;
        int coinUnits = coins % 10;
        int costTens = cost / 10;
        int costUnits = cost % 10;
        if (cost != -1) {
            ShowCoinCounts(coinTens, coinUnits, costTens, costUnits);
        }
    }
    TickHint();
    TickScreenFade();
    return FLOWJUMP_STAY;
}

/* Draws one of the hint lines, if it is up. */
static inline void DrawHintSprite(Sprite *&sprite) {
    if (sprite) {
        sprite->alpha = g_flowHintAlpha;
        sprite->Draw();
    }
}

/* The button hint at the bottom with its captions. */
inline void clFlow::DrawHint() {
    if (g_flowHintAlpha > 0.0f) {
        DrawHintSprite(g_flowHintSpriteA);
        DrawHintSprite(g_flowHintSpriteB);
        if (g_flowHintVariant == 0)
            SprSlot_Create(RES_JOU_CAPTION_SELECT, 5, 0, 0, 0);
        else
            SprSlot_Create(RES_JOU_CAPTION_SELECT, 5, 0, 0, 0);
        SprSlot_SetPos(244.0f, 450.0f);
        SprSlot_SetColor(1.0f, 1.0f, 1.0f, g_flowHintAlpha);
        SprSlot_Commit();
        if (g_flowHintVariant == 0)
            SprSlot_Create(RES_JOU_CAPTION_OK, 5, 0, 0, 0);
        else
            SprSlot_Create(RES_JOU_CAPTION_OK, 5, 0, 0, 0);
        SprSlot_SetPos(400.0f, 450.0f);
        SprSlot_SetColor(1.0f, 1.0f, 1.0f, g_flowHintAlpha);
        SprSlot_Commit();
    }
}

/* The black sheet over the screen between two screens. */
inline void clFlow::DrawScreenFade() {
    if (g_screenFadeIn || g_screenFadeOut) {
        SprSlot_Create(2, 6, 0, 0, 0);
        SprSlot_SetScale(640.0f, 480.0f);
        SprSlot_SetPos(320.0f, 240.0f);
        /* Original slip: SprSlot_SetColor takes 0-1 and multiplies by 255;
         * the byte keeps the low 8 bits, so the colour is 1 (black) and the
         * alpha 1, 26, ... 126 as the level rises (original_bugs.md). */
        SprSlot_SetColor(255.0f, 255.0f, 255.0f, (float)(255 - g_screenFadeLevel * 25));
        SprSlot_Commit();
        SprSlot_Create(RES_VS_WAIT_BAR, 6, 0, 0, 0);
        SprSlot_SetPos(320.0f, 374.0f + g_screenFadeY);
        SprSlot_Commit();
        SprSlot_Create(RES_VS_WAIT_TEXT, 6, 0, 0, 0);
        SprSlot_SetPos(320.0f, 366.0f + g_screenFadeY);
        SprSlot_Commit();
    }
}

/* The shared sprites behind the screen, the screen itself and the fade; the
 * timer, coin display and hint are drawn after the fade. */
void clFlow::Draw() {
    DrawSprite(g_flowBgSprite);
    DrawSprite(g_flowBannerSprite);
    DrawSprite(g_flowGuideSprite);
    DrawSprite(g_flowCaptionSprite);
    if (child) child->Draw();
    DrawScreenFade();
    if (g_flowTimerRingStyle != -1 && g_flowTimerRingSprites[g_flowTimerRingStyle])
        g_flowTimerRingSprites[g_flowTimerRingStyle]->Draw();
    if (g_flowTimerDigitStyle != -1 && g_flowTimerDigitSprites[g_flowTimerDigitStyle])
        g_flowTimerDigitSprites[g_flowTimerDigitStyle]->Draw();
    DrawSprite(g_flowCoinSprite);
    DrawHint();
    SpriteHandle_DrawAllLayersThunk1();
}

/* Makes the background of the game mode and the banner over it, or takes both
 * away. Returns 0 when that is already so. */
int SetupBgSprites(unsigned char enable) {
    if (g_flowBannerState >= FLOWBANNER_OPENING && enable == 1) {
        return 0;
    }
    if (g_flowBannerState == FLOWBANNER_NONE && enable == 0) {
        return 0;
    }
    if (enable) {
        g_flowBannerState = FLOWBANNER_OPENING;
        switch (g_gameMode) {
        case GAMEMODE_TA:
            g_flowBgSprite = new Sprite(SPR_TAB_HBG3, 1, 0);
            break;
        case GAMEMODE_VS:
            g_flowBgSprite = new Sprite(SPR_TAB_HBG2, 1, 0);
            break;
        case GAMEMODE_GP:
        default:
            g_flowBgSprite = new Sprite(SPR_TAB_HBG, 1, 0);
            break;
        }
        g_flowBannerSprite = new Sprite(SPR_ANI_HBG_001, 1, 0);
    } else {
        delete g_flowBgSprite;
        delete g_flowBannerSprite;
        g_flowBannerState = FLOWBANNER_NONE;
        g_flowBgSprite = 0;
        g_flowBannerSprite = 0;
    }
    return 1;
}

/* With flag, puts the banner on its alternate animation; without, puts the
 * background on the game mode's animation (the banner only has to exist). */
int FlowModeBanner_SetAnim(unsigned char flag) {
    Sprite *sprite = g_flowBannerSprite;
    if (sprite == 0) {
        return 0;
    }
    if (flag) {
        sprite->SetupAnim(SPR_TAB_VSWAIT_BG, 1, 0);
    } else {
        switch (g_gameMode) {
        case GAMEMODE_TA:
            g_flowBgSprite->SetupAnim(SPR_TAB_HBG3, 1, 0);
            break;
        case GAMEMODE_VS:
            g_flowBgSprite->SetupAnim(SPR_TAB_HBG2, 1, 0);
            break;
        case GAMEMODE_GP:
        default:
            g_flowBgSprite->SetupAnim(SPR_TAB_HBG, 1, 0);
            break;
        }
    }
    return 1;
}

/* Opens the guide bar with title line value. Returns 0 outside the menus. */
int FlowGuide_Open(int value) {
    if (!g_flowActive) {
        return 0;
    }
    delete g_flowGuideSprite;
    g_flowGuideMsgId = value;
    g_flowGuideSprite = new Sprite(SPR_ANI_TITLE_FONT_START, 0, 0);
    g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, value);
    g_flowGuideSprite->Preload();
    g_flowGuideSprite->SetPos(-26.0f, 45.0f);
    g_flowGuideState = GUIDE_OPENING;
    return 1;
}

/* Changes the open guide bar's text to title line value (the loop animation);
 * 0 when the bar is not open. */
int FlowGuide_SetText(int value) {
    if (g_flowGuideSprite == 0) {
        return 0;
    }
    if (g_flowGuideState != GUIDE_SHOWN) {
        return 0;
    }
    g_flowGuideMsgId = value;
    ShowGuideText(value);
    return 1;
}

/* Starts the open guide bar's closing animation with its text. */
int FlowGuide_Close(void) {
    if (g_flowGuideSprite == 0) {
        return 0;
    }
    if (g_flowGuideState != GUIDE_SHOWN) {
        return 0;
    }
    g_flowGuideSprite->SetupAnim(SPR_ANI_TITLE_FONT_END, 0, 0);
    g_flowGuideSprite->SetAnimParam(RES_TITLE_CARD_QUESTION, g_flowGuideMsgId);
    g_flowGuideSprite->Preload();
    g_flowGuideSprite->SetPos(-26.0f, 45.0f);
    g_flowGuideSprite->SetLoop(0);
    g_flowGuideState = GUIDE_CLOSING;
    return 1;
}

unsigned char FlowGuide_IsActive(void) {
    if (g_flowGuideSprite != 0) {
        return 1;
    }
    return g_flowGuideState != GUIDE_OPENING;
}

/* The plate behind the rounds or cups, of the normal or the ura page. */
static inline void OpenCupPlate(unsigned char alt) {
    if (alt) {
        g_flowCaptionSprite = new Sprite(SPR_TAB_CUPSEL_UBG, 1, 0);
    } else {
        g_flowCaptionSprite = new Sprite(SPR_TAB_CUPSEL_OBG, 1, 0);
    }
}

/* Opens the caption of a flow screen: kind is the flow (FLOW_ROUND,
 * FLOW_CHARA or FLOW_CUP), alt picks the ura version of the round and cup
 * captions, and portrait is the character portrait. The round caption opens
 * by growing from a line, which is what CAPTION_DECIDED does; the others play
 * their opening. */
int FlowCaption_Open(int kind, unsigned char alt, short portrait) {
    if (g_flowCaptionSprite != 0) {
        return 0;
    }
    g_flowCaptionTimer = 0;
    g_flowCaptionKind = kind;
    g_flowCaptionAlt = alt;
    g_flowCaptionParam = portrait;
    if (kind == FLOW_ROUND) {
        OpenCupPlate(alt);
        g_flowCaptionSprite->SetPos(320.0f, 210.0f);
        g_flowCaptionSprite->SetScaleY(0.0f);
        g_flowCaptionSprite->SetLoop(1);
        g_flowCaptionState = CAPTION_DECIDED;
        return 1;
    }
    if (kind == FLOW_CHARA) {
        g_flowCaptionSprite = new Sprite(SPR_ANI_CHARASEL_BASE_START, 1, 0);
        g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, portrait);
        g_flowCaptionSprite->SetPos(320.0f, 348.0f);
    }
    if (kind == FLOW_CUP) {
        OpenCupPlate(alt);
        g_flowCaptionSprite->SetPos(320.0f, 191.0f);
    }
    g_flowCaptionState = CAPTION_OPENING;
    return 1;
}

/* Moves the open caption on (CAPTION_DECIDED); the character caption first
 * shows portrait value in its decide animation. */
int FlowCaption_Decide(short value) {
    if (g_flowCaptionSprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != CAPTION_SHOWN) {
        return 0;
    }
    g_flowCaptionTimer = 0;
    g_flowCaptionState = CAPTION_DECIDED;
    if (g_flowCaptionKind == FLOW_CHARA) {
        g_flowCaptionSprite->SetupAnim(SPR_ANI_CHARASEL_BASE_CHANGE, 0, 0);
        g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, value);
        g_flowCaptionSprite->Preload();
    }
    return 1;
}

/* Changes the portrait on the character select's base while it is shown. */
int FlowCaption_SetValue(short value) {
    if (g_flowCaptionSprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != CAPTION_SHOWN) {
        return 0;
    }
    g_flowCaptionSprite->SetupAnim(SPR_TAB_CHARASEL_BASE, 0, 0);
    g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, value);
    g_flowCaptionSprite->Preload();
    g_flowCaptionSprite->SetLoop(1);
    return 1;
}

/* Starts the closing animation of a caption that is waiting. */
int FlowCaption_Exit(void) {
    if (g_flowCaptionSprite == 0) {
        return 0;
    }
    if (g_flowCaptionState != CAPTION_WAITING) {
        return 0;
    }
    if (g_flowCaptionAlt) {
        g_flowCaptionSprite->SetupAnim(SPR_ANI_CUPSEL_UBG_END, 1, 0);
    } else {
        g_flowCaptionSprite->SetupAnim(SPR_ANI_CUPSEL_OBG_END, 1, 0);
    }
    g_flowCaptionState = CAPTION_CLOSING;
    return 1;
}

/* Starts the closing animation; the character select's base closes with the
 * portrait value. */
int FlowCaption_Close(short value) {
    if (g_flowCaptionSprite == 0) {
        return 0;
    }
    if (g_flowCaptionState <= CAPTION_SHOWN) {
        g_flowCaptionSprite->SetupAnim(SPR_ANI_CHARASEL_BASE_END, 0, 0);
        g_flowCaptionSprite->SetAnimParam(RES_CHARA_PORTRAIT_MARIO, value);
        g_flowCaptionSprite->Preload();
    } else {
        g_flowCaptionSprite->SetupAnim(SPR_ANI_BLUE_PLATE_03_END, 1, 0);
    }
    g_flowCaptionState = CAPTION_CLOSING;
    return 1;
}

/* Starts the menu music unless it has been started. */
int InitBGM(void) {
    if (g_flowBgmStarted != 0) {
        return 0;
    }
    clSound::stopAllStreams();
    clSound::playStream(BGM_SYS_SLT, 0);
    clSound::setStreamVolume(BGM_SYS_SLT, clSound::getBgmVolume());
    g_flowBgmStarted = 1;
    return 1;
}

/* Sets the menu countdown (below 100; negative hides it). From 6 seconds down
 * it beeps once as each whole second is crossed, six beeps in all, re-armed
 * whenever the time is above 7 or hidden. */
int FlowTimer_Set(float value) {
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
    unsigned char crossed = 0;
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
        SoundMgr_Play(SE_TIME_WARNING);
        --g_flowTimerBeepsLeft;
    }
    g_flowTimerValue = value;
    return 1;
}

/* not <math.h>: MWCC takes it, but the host build's <math.h> then rejects the
 * modf call below (tried) */
extern "C" double modf(double, double *);

/* Shows the countdown: two digits from 10 up, one big digit from 6 to 9
 * and the red digits below 6, with a ring that turns once a second (its
 * style changes when the time drops below 6). The fraction of the second
 * drives both animations. */
int FlowTimer_UpdateDigits(void) {
    if (g_flowTimerValue < 0.0f) return 0;
    if (g_flowTimerShown != g_flowTimerValue) {
        double integral;
        int digit = (int)g_flowTimerValue;
        if ((float)digit >= 10.0f) {
            g_flowTimerDigitStyle = TIMER_TWO_DIGITS;
            *g_flowTimerDigitParams[1] = RES_JOU_DIGIT_0 + digit / 10;
            *g_flowTimerDigitParams[0] = RES_JOU_DIGIT_0 + digit % 10;
        } else if ((float)digit >= 6.0f) {
            g_flowTimerDigitStyle = TIMER_ONE_DIGIT;
            *g_flowTimerDigitParams[2] = RES_JOU_DIGIT_0 + digit % 10;
        } else {
            g_flowTimerDigitStyle = TIMER_RED_DIGIT;
            *g_flowTimerDigitParams[4] = RES_JOU_RED_DIGIT_0 + digit % 10;
        }
        double phase = modf(g_flowTimerValue, &integral);
        if ((signed char)integral != g_flowTimerSecond) {
            if ((signed char)integral >= 6) {
                /* Original slip: the second is -1 before the first one
                 * shown, never below, so ring 0 is never used
                 * (original_bugs.md). */
                if (g_flowTimerSecond < -1)
                    g_flowTimerRingStyle = RING_START;
                else
                    g_flowTimerRingStyle = RING_LOOP;
            } else {
                if (g_flowTimerSecond >= 6)
                    g_flowTimerRingStyle = RING_LAST5_START;
                else
                    g_flowTimerRingStyle = RING_LAST5_LOOP;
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

/* Shows the coins a player has put in and the price of a credit; -1 takes the
 * display away. */
void FlowCoinDisplay_Show(int player) {
    if (player != -1 && g_flowCoinSprite != 0) return;
    if (player == -1 && g_flowCoinSprite == 0) return;
    if (player != -1) {
        int coins = CreditMgr_GetCoinCount(0, player);
        int cost = CreditMgr_GetCoinsPerStart(player);
        g_flowCoinPlayer = player;
        int coinsTens = coins / 10;
        int coinsUnits = coins % 10;
        int costTens = cost / 10;
        int costUnits = cost % 10;
        g_flowCoinSprite = new Sprite(SPR_TAB_CREDIT, 1, 0);
        g_flowCoinTensDigit = g_flowCoinSprite->FindParam(RES_CREDITS_DIGIT_0);
        g_flowCoinUnitsDigit = g_flowCoinSprite->FindParam(RES_CREDITS_DIGIT_1);
        g_flowCostTensDigit = g_flowCoinSprite->FindParam(RES_CREDITS_DIGIT_2);
        g_flowCostUnitsDigit = g_flowCoinSprite->FindParam(RES_CREDITS_DIGIT_3);
        g_flowCoinSprite->SetPos(560.0f, 453.0f);
        g_flowCoinSprite->SetLoop(1);
        g_flowCoinSprite->layer = 7;
        if (cost != -1) {
            ShowCoinCounts(coinsTens, coinsUnits, costTens, costUnits);
        } else {
            g_flowCoinSprite->SetAnimParam(RES_CREDITS, RES_CREDITS_FREE_PLAY);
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

void PlaySelectChangeSE(void) {
    SoundMgr_Play(SE_MENU_SELECT_CHANGE);
}

void PlayCursorMoveSE(void) {
    SoundMgr_Play(SE_MENU_CURSOR);
}

void PlayDecideSE(void) {
    SoundMgr_Play(SE_MENU_DECIDE);
}

void PlayKeyPressSE(void) {
    SoundMgr_Play(SE_MENU_KEY);
}

void PlayNameDecideSE(void) {
    SoundMgr_Play(SE_MENU_DECIDE);
}

/* Says the chosen character's name (clFlowChara passes g_characterId; the
 * parameter stays unsigned, as the switch compares it). Blinky has a Japanese
 * and an English line. */
void PlayCharacterNameVoice(unsigned int chara) {
    int id;

    switch (chara) {
    case CHARA_LUIGI:
        id = SE_VOICE_LUIGI;
        break;
    case CHARA_WARIO:
        id = SE_VOICE_WARIO;
        break;
    case CHARA_PEACH:
        id = SE_VOICE_PEACH;
        break;
    case CHARA_BOWSER:
        id = SE_VOICE_BOWSER;
        break;
    case CHARA_TOAD:
        id = SE_VOICE_TOAD;
        break;
    case CHARA_DK:
        id = SE_VOICE_DK;
        break;
    case CHARA_YOSHI:
        id = SE_VOICE_YOSHI;
        break;
    case CHARA_PACMAN:
        id = SE_VOICE_PACMAN;
        break;
    case CHARA_MSPACMAN:
        id = SE_VOICE_MSPACMAN;
        break;
    case CHARA_BLINKY:
        if (isEnglishVersion() == 0) {
            id = SE_VOICE_BLINKY;
        } else {
            id = SE_VOICE_BLINKY_E;
        }
        break;
    case CHARA_WALUIGI:
        id = SE_VOICE_WALUIGI;
        break;
    case CHARA_MAMETCH:
        id = SE_VOICE_MAMETCH;
        break;
    case CHARA_MARIO:
    default:
        id = SE_VOICE_MARIO;
        break;
    }
    SoundMgr_Play(id);
}

/* Fades the "please wait" screen in; y moves its two banners. */
void StartScreenFade(float y) {
    if (g_screenFadeIn == 0) {
        g_screenFadeIn = 1;
        g_screenFadeOut = 0;
        g_screenFadeY = y;
    }
}

/* Turns a running fade-in into a fade-out; with reset clears the fade. */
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
