#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/CupSide.h"
#include "game/PlayerData.h"
#include "game/types/clFlowCup.h"
#include "game/types/SpriteAnimSample.h"
#include "game/SpriteGroupCreate.h"
#include "game/PCBCheck.h"
#include "game/clGame.h"
#include "game/PlayerDataCard.h"
#include "game/InputMgr.h"
#include "game/PlayerData_IsUraUnlocked.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
/* clFlowCup (0x801C64DC..0x801C9288): the cup select page of the flow, with
 * the figure screen's per-cup round availability (RefreshUnlocks). */
/* Figure screen: the first label of each cup (+8 for the second page). */
extern "C" const short g_figureCupLabelIds[8] = {7842, 7843, 7844, 7845, 7846, 7847, 7848, 7849};

/*
 * clFlowCup::Draw    @ 0x801C7360 (0x3CC)
 * clFlowCup::Update  @ 0x801C772C (0x11C8)
 * clFlowCup::~clFlowCup @ 0x801C88F4 (0x1C0)
 * clFlowCup::clFlowCup @ 0x801C8AB4 (0x7D4)
 *
 * Keep fragment order equal to target extab/extabindex and .text order.
 */

struct CupName {
    short id0;
    short id1;
    float xJp;
    float xEn;
};

extern "C" {
extern CupName g_cupNames[];
#include "game/SpriteHandle.h"

#include "game/BootDispatcher.h"

inline void clFlowCup::DrawSide() {
    if (arrowLeft != 0 && showArrowLeft != 0) {
        arrowLeft->Draw();
    }
    if (arrowRight != 0 && showArrowRight != 0) {
        arrowRight->Draw();
    }
}

CupIcon g_cupIconIds[10] = {
    { RES_CUPSEL_ICON_YI, RES_CUPSEL_NAME_YI, 90.0f, 185.0f },
    { RES_CUPSEL_ICON_MR, RES_CUPSEL_NAME_MR, 161.0f, 263.0f },
    { RES_CUPSEL_ICON_DN, RES_CUPSEL_NAME_DN, 221.0f, 185.0f },
    { RES_CUPSEL_ICON_DK, RES_CUPSEL_NAME_DK, 292.0f, 263.0f },
    { RES_CUPSEL_ICON_WC, RES_CUPSEL_NAME_WC, 353.0f, 185.0f },
    { RES_CUPSEL_ICON_PC, RES_CUPSEL_NAME_PC, 424.0f, 263.0f },
    { RES_CUPSEL_ICON_KP, RES_CUPSEL_NAME_KP, 484.0f, 185.0f },
    { RES_CUPSEL_ICON_RB, RES_CUPSEL_NAME_RB, 555.0f, 263.0f },
    { RES_CUPSEL_ICON_RB_LOCKED, RES_CUPSEL_NAME_RB, 555.0f, 263.0f },
    { 0, 0, 0.0f, 0.0f },
};

/* The cup banner under the tiles (RES_CUPSEL_BANNER_*), by cursor. */
short g_cupBannerIds[10] = {
    RES_CUPSEL_BANNER_YI, RES_CUPSEL_BANNER_MR, RES_CUPSEL_BANNER_DN, RES_CUPSEL_BANNER_DK, RES_CUPSEL_BANNER_WC,
    RES_CUPSEL_BANNER_PC, RES_CUPSEL_BANNER_KP, RES_CUPSEL_BANNER_RB, 0, 0,
};

CupName g_cupNames[9] = {
    { RES_CUPSEL_LEVEL_EASY, RES_CUP_NAME_YI, 127.0f, 142.0f },
    { RES_CUPSEL_LEVEL_EASY, RES_CUP_NAME_MR, 117.0f, 137.0f },
    { RES_CUPSEL_LEVEL_NORMAL, RES_CUP_NAME_DN, 137.0f, 157.0f },
    { RES_CUPSEL_LEVEL_NORMAL, RES_CUP_NAME_DK, 102.0f, 102.0f },
    { RES_CUPSEL_LEVEL_NORMAL, RES_CUP_NAME_WC, 117.0f, 137.0f },
    { RES_CUPSEL_LEVEL_HARD, RES_CUP_NAME_PC, 132.0f, 152.0f },
    { RES_CUPSEL_LEVEL_HARD, RES_CUP_NAME_KP, 112.0f, 152.0f },
    { RES_CUPSEL_LEVEL_HARD, RES_CUP_NAME_RB, 132.0f, 162.0f },
    { 0, 0, 0.0f, 0.0f },
};

/* === clFlowCup::Update === */
struct InputManager;

const CupSide g_cupArrowPositions[8] = {
    { 52.0f, 192.0f, -130.0f, 132.0f, 192.0f, -50.0f },
    { 114.0f, 195.0f, 130.0f, 210.0f, 195.0f, 50.0f },
    { 183.0f, 192.0f, -130.0f, 263.0f, 192.0f, -50.0f },
    { 245.0f, 195.0f, 130.0f, 341.0f, 195.0f, 50.0f },
    { 315.0f, 192.0f, -130.0f, 395.0f, 192.0f, -50.0f },
    { 377.0f, 195.0f, 130.0f, 473.0f, 195.0f, 50.0f },
    { 446.0f, 192.0f, -130.0f, 526.0f, 192.0f, -50.0f },
    { 508.0f, 195.0f, 130.0f, 604.0f, 195.0f, 50.0f }
};
extern short g_cupBannerIds[];

/* Sets the alpha of the four next/open marks and the message. */
inline void clFlowCup::SetPairAlpha(float a) {
    pairs[0].nextMark->alpha = a;
    pairs[0].openMark->alpha = a;
    pairs[1].nextMark->alpha = a;
    pairs[1].openMark->alpha = a;
    pairs[2].nextMark->alpha = a;
    pairs[2].openMark->alpha = a;
    pairs[3].nextMark->alpha = a;
    pairs[3].openMark->alpha = a;
    message->alpha = a;
    pairAlpha = a;
}

inline void clFlowCup::ShowCupBanner(int sel) {
    if (banner != 0 && bannerState == 1) {
        bannerSel = sel;
        banner->SetupAnim(SPR_TAB_CUPSEL_INFOBASE, 0, 0);
        banner->SetAnimParam(RES_CUPSEL_BANNER_YI, g_cupBannerIds[bannerSel]);
        banner->Preload();
        banner->SetLoop(1);
    }
}

inline void Sprite::SetX(float x) {
    this->x = x;
}

static void TurnArrow(Sprite **arrow, float deg);

/* Refreshes the cup's rounds and puts the page arrows beside the cursor:
 * the left one hides on the first cup of the first page, the right one on
 * the last cup unless the ura page is open, and on cup 6 while the last
 * cup is still locked. */
inline void clFlowCup::UpdateSides() {
    Sprite *spr;

    RefreshUnlocks(cursor);
    showArrowLeft = 0;
    spr = arrowLeft;
    if (spr != 0) {
        spr->SetPos(g_cupArrowPositions[cursor].x0, g_cupArrowPositions[cursor].y0);
        TurnArrow(&arrowLeft, g_cupArrowPositions[cursor].rot0);
        if (cursor != 0 || mode == clFlowCup::PAGE_SECOND) {
            showArrowLeft = 1;
        }
    }
    showArrowRight = 0;
    spr = arrowRight;
    if (spr != 0) {
        { float x = g_cupArrowPositions[cursor].x1; spr->SetPos(x, g_cupArrowPositions[cursor].y1); }
        TurnArrow(&arrowRight, g_cupArrowPositions[cursor].rot1);
        if (cursor != 7) {
            showArrowRight = 1;
        }
        if (mode == clFlowCup::PAGE_FIRST && PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
            showArrowRight = 1;
        }
        if (mode == clFlowCup::PAGE_FIRST && cursor == 6 && lastCupOpen == 0) {
            showArrowRight = 0;
        }
        if (mode == clFlowCup::PAGE_SECOND && cursor == 6 && lastCupOpenSecond == 0) {
            showArrowRight = 0;
        }
    }
}

inline int clFlowCup::GetRound() {
    int round = 0;
    if (mode == clFlowCup::PAGE_SECOND) {
        round = 4;
    }
    return round;
}

/* === clFlowCup::clFlowCup === */
/* === .data 0x8049AD58..0x8049AE70 (owned by this TU) === */

}

clFlowCup::clFlowCup() {
    int i;
    int count;
    SpriteSystem_EnsureInit();
    PCBComm_PackAndTriggerCardSnapshot();
    SetSyncTarget(FLOW_CUP);
    PreloadResource(g_cupNames[0].id0);
    PreloadResource(g_cupNames[0].id1);
    PreloadResource(RES_CUPNAME_GLOW);
    PreloadResource(RES_TITLE_CUP_SELECT);
    PreloadResource(RES_CUPSEL_ICON_YI);
    PreloadResource(RES_CUPSEL_ICON_GLOW);
    PreloadResource(RES_ROUND_1);
    PreloadResource(RES_ROUND_1_GLOW);
    PreloadResource(RES_ROUND_BANNER_YI);
    PreloadResource(RES_ROUND_BANNER_GLOW);
    PreloadResource(RES_CUPSEL_NAME_YI);
    PreloadResource(RES_CUPSEL_NAME_GLOW);
    PreloadResource(RES_CUPSEL_BANNER_YI);
    PreloadResource(RES_CUPSEL_BANNER_GLOW);
    PreloadResource(RES_TROPHY_1);
    PreloadResource(RES_TROPHY_2);
    PreloadResource(RES_TROPHY_3);
    PreloadResource(RES_TROPHY_GLOW);
    PreloadResource(RES_JOU_PEDALS_0);
    PreloadResource(RES_JOU_PEDALS_GLOW);
    for (i = 0; i < 9; i++) {
        slots[i].state = TILE_NONE;
        slots[i].phase = 0;
        slots[i].ticks = 0;
        slots[i].sprite = 0;
    }
    cursor = 0;
    nextScene = -1;
    state = STATE_OPEN;
    advance = 0;
    timer = 0;
    pageBack = 0;
    banner = 0;
    bannerState = 0;
    message = 0;
    unlockedRounds = 0;
    showPageBack = 0;
    pairAlpha = 0.0f;
    timeLeft = 20.0f;
    mode = PlayerData_IsUraUnlocked(&g_playerData, g_ccClass);
    pageTitle = 0;
    pageCaption = 0;
    arrowLeft = 0;
    arrowRight = 0;
    cupSlideX = 0.0f;
    frameSlideX = 0.0f;
    labelParam = 0;
    valueParam = 0;
    lastCupOpen = 0;
    lastCupOpenSecond = 0;
    lastCupOpen = g_allCupsComplete[g_ccClass];
    if (mode == clFlowCup::PAGE_SECOND) {
        lastCupOpen = 1;
    }
    {
        PlayerData *pd = &g_playerData;
        int n = 0;
        for (int k = 1; k < 9; k++) {
            if (PlayerData_HasReachedRound(pd, g_ccClass, k, 7) == 1) {
                n++;
            }
        }
        count = n;
    }
    lastCupOpenSecond = count >= 7;
    if (!IsCardPlayAvailable()) {
        lastCupOpen = lastCupOpenSecond = 1;
    }
    pairs[0].nextMark = new Sprite(SPR_TAB_CUPSEL_R_1, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].nextMark = new Sprite(SPR_TAB_CUPSEL_R_2, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].nextMark = new Sprite(SPR_TAB_CUPSEL_R_3, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].nextMark = new Sprite(SPR_TAB_CUPSEL_R_4, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[0].openMark = new Sprite(SPR_TAB_CUPSEL_R_C1, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].openMark = new Sprite(SPR_TAB_CUPSEL_R_C2, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].openMark = new Sprite(SPR_TAB_CUPSEL_R_C3, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].openMark = new Sprite(SPR_TAB_CUPSEL_R_C4, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        roundState[i] = -1;
    }
    message = new Sprite(SPR_TAB_TROPHY, 1, 553.0f, 370.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    labelParam = message->FindParam(0x175B);
    valueParam = message->FindParam(RES_TROPHY_1_MR);
    RefreshUnlocks(cursor);
    for (int k = 0; k < 9; k++) {
        icons[k] = new Sprite(SPR_TAB_CUPFIG_NONSEL_STD, 1, 0);
        icons[k]->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[k].label);
        icons[k]->SetPos(640.0f + g_cupIconIds[k].x, g_cupIconIds[k].y);
        icons[k]->SetScale(0.7f);
    }
    switchBack = new Sprite(SPR_TAB_CUPSEL_U_LINE, 1, 962.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchTitle = new Sprite(SPR_TAB_CUPSEL_UBG, 1, 960.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchCaption = new Sprite(SPR_TAB_TITLE_FONT016_2, 0, -666.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    if (mode == clFlowCup::PAGE_SECOND) {
        pageTitle = new Sprite(SPR_ANI_CUPSEL_UBG_START, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(SPR_TAB_TITLE_FONT016_2, 0, -26.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        pageTitle = new Sprite(SPR_ANI_CUPSEL_OBG_START, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(SPR_ANI_TITLE_FONT_START, 0, -26.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
    }
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    InitBGM();
    FlowTimer_Set(-1.0f);
    SetupBgSprites(1);
    CreateBanner();
    InitRumbleController(1);
}

clFlowCup::~clFlowCup() {
    int i;
    int j;

    DestroyRumbleController();
    g_roundIndex = GetRound();
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    ReleaseResource(g_cupNames[0].id1);
    ReleaseResource(g_cupNames[0].id0);
    delete arrowLeft;
    delete arrowRight;
    delete pageBack;
    delete pageTitle;
    delete pageCaption;
    delete message;
    delete banner;
    delete switchBack;
    delete switchTitle;
    delete switchCaption;
    for (i = 0; i < 9; i++) {
        delete slots[i].sprite;
        delete icons[i];
    }
    for (j = 0; j < 4; j++) {
        delete pairs[j].nextMark;
        delete pairs[j].openMark;
    }
    SpriteSystem_ReleaseResources();
}

/* One frame of the cup select: STATE_OPEN brings the eight cup tiles in one
 * after another and at frame 60 starts the timer, arrows and lamp;
 * STATE_SELECT moves the choice with the wheel (the eighth cup only once it
 * is open; past the last cup of the first page to the second, ura, page once
 * the class's ura rounds are open, and back) and shows the cup's banner, and a
 * press or the time running out sets the course parameters of the cup;
 * STATE_DECIDED leaves the chosen tile at frame 60; STATE_CLOSE slides the
 * frame out and returns the next scene once the banner has played out;
 * STATE_PAGE_TURN slides the pages over 20 frames. Returns -1 until then. */
int clFlowCup::Update() {
    int i;
    int j;

    RumbleUpdate();
    if (advance != 0) {
        state++;
        advance = 0;
    }
    timer++;
    switch (state) {
    case clFlowCup::STATE_OPEN:
        if (timer == 1) {
            SetTileState(0, TILE_APPEAR);
        }
        if (timer == 6) {
            SetTileState(1, TILE_APPEAR);
        }
        if (timer == 10) {
            SetTileState(2, TILE_APPEAR);
        }
        if (timer == 14) {
            SetTileState(3, TILE_APPEAR);
        }
        if (timer == 18) {
            SetTileState(4, TILE_APPEAR);
        }
        if (timer == 20) {
            SetTileState(5, TILE_APPEAR);
        }
        if (timer == 22) {
            SetTileState(6, TILE_APPEAR);
        }
        if (timer == 26) {
            SetTileState(7, TILE_APPEAR);
        }
        if (timer == 30) {
            if (mode == clFlowCup::PAGE_SECOND) {
                pageTitle->SetupAnim(SPR_TAB_CUPSEL_UBG, 1, 0);
                pageCaption->SetupAnim(SPR_TAB_TITLE_FONT016_2, 1, 0);
            } else {
                pageTitle->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
                pageCaption->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 1, 0);
                pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
            }
        }
        if (timer == 40) {
            if (mode == clFlowCup::PAGE_SECOND) {
                pageBack = new Sprite(SPR_TAB_CUPSEL_U_LINE, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            } else {
                pageBack = new Sprite(SPR_TAB_CUPSEL_O_LINE, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            }
            showPageBack = 1;
        }
        if (timer == 60) {
            arrowLeft = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 0);
            arrowRight = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 0);
            arrowLeft->SetLoop(1);
            arrowRight->SetLoop(1);
            SetTileState(cursor, TILE_SELECTED);
            UpdateSides();
            FlowTimer_Set(timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            advance = 1;
            SetRumbleOutput(0, 1);
        }
        if (timer >= 18 && timer <= 30) {
            SetPairAlpha(((float)timer - 18.0f) / 12.0f);
        }
        break;
    case clFlowCup::STATE_SELECT: {
        int prev = cursor;
        int st;

        if (teSingleton<clMenuInput>::GetInstance() != 0) {
            {
                clMenuInput *st = teSingleton<clMenuInput>::GetInstance();
                cursor += st->dir;
            }
            if (cursor > 6) {
                if (mode == clFlowCup::PAGE_FIRST && lastCupOpen == 0) {
                    cursor = 6;
                }
                if (mode == clFlowCup::PAGE_SECOND && lastCupOpenSecond == 0) {
                    cursor = 6;
                }
            }
            if (cursor > 7) {
                cursor = 7;
                if (mode == clFlowCup::PAGE_FIRST &&
                    PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
                    switchBack->SetupAnim(SPR_TAB_CUPSEL_U_LINE, 1, 0);
                    switchTitle->SetupAnim(SPR_TAB_CUPSEL_UBG, 1, 0);
                    switchCaption->SetupAnim(SPR_TAB_TITLE_FONT016_2, 1, 0);
                    mode = clFlowCup::PAGE_SECOND;
                    cursor = 0;
                    state = clFlowCup::STATE_PAGE_TURN;
                    timer = 0;
                }
            }
            if (cursor < 0) {
                cursor = 0;
                if (mode == clFlowCup::PAGE_SECOND) {
                    switchBack->SetupAnim(SPR_TAB_CUPSEL_O_LINE, 1, 0);
                    switchTitle->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
                    switchCaption->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 1, 0);
                    switchCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
                    mode = clFlowCup::PAGE_FIRST;
                    cursor = 7;
                    state = clFlowCup::STATE_PAGE_TURN;
                    timer = 0;
                }
            }
        }
        if (prev != cursor) {
            SetTileState(prev, TILE_UNSELECTED);
            SetTileState(cursor, TILE_SELECTED);
            ShowCupBanner(cursor);
            UpdateSides();
            PlaySelectChangeSE();
        }
        st = nextScene;
        switch (st) {
        case -1:
            CountDown();
            GetInputManager()->GetPlayer(0);
            if (teSingleton<clMenuInput>::GetInstance()->held == 1 || timeLeft < 0.0f) {
                SetRumbleMode(0, RUMBLE_FLASH, 1);
                MenuInput_Disable();
                if (cursor == 0) {
                    SetCourseParams(CUP_YI, 0, 0, 0);
                }
                if (cursor == 1) {
                    SetCourseParams(CUP_MR, 0, 0, 0);
                }
                if (cursor == 2) {
                    SetCourseParams(CUP_DN, 0, 0, 0);
                }
                if (cursor == 3) {
                    SetCourseParams(CUP_DK, 0, 0, 0);
                }
                if (cursor == 4) {
                    SetCourseParams(CUP_WC, 0, 0, 0);
                }
                if (cursor == 5) {
                    SetCourseParams(CUP_PC, 0, 0, 0);
                }
                if (cursor == 6) {
                    SetCourseParams(CUP_KP, 0, 0, 0);
                }
                if (cursor == 7) {
                    SetCourseParams(CUP_RB, 0, 0, 0);
                }
                StopTimer();
            }
            FlowTimer_Set(timeLeft);
            st = nextScene;
            break;
        }
        if (st != -1) {
            for (i = 0; i < 9; i++) {
                if (i == cursor) {
                    SetTileState(i, TILE_CHOSEN);
                } else {
                    SetTileState(i, TILE_DISMISS);
                }
            }
            delete pageBack;
            delete arrowLeft;
            delete arrowRight;
            pageBack = 0;
            timer = 0;
            arrowLeft = 0;
            arrowRight = 0;
            advance = 1;
            g_flowHintFade = -1;
            FlowCaption_Open(FLOW_CUP, mode, 0);
        }
        break;
    }
    case clFlowCup::STATE_DECIDED:
        if (timer == 60) {
            SetTileState(cursor, TILE_LEAVE);
            FlowGuide_Close();
            if (banner != 0 && bannerState == 1) {
                bannerState = 2;
                banner->SetupAnim(SPR_ANI_CUPSEL_INFOBASE_END, 0, 0);
                banner->SetAnimParam(RES_CUPSEL_BANNER_YI, g_cupBannerIds[bannerSel]);
                banner->Preload();
            }
            showPageBack = 0;
            timer = 0;
            advance = 1;
            SetRumbleOutput(0, 0);
        }
        break;
    case clFlowCup::STATE_CLOSE:
        if (timer <= 10) {
            SetPairAlpha(1.0f - (float)timer / 10.0f);
            frameSlideX = -640.0f * ((float)timer / 10.0f);
        }
        if (timer >= 22 && banner == 0) {
            return nextScene;
        }
        break;
    case clFlowCup::STATE_PAGE_TURN: {
        float base;
        const CupIcon *mark;

        if (mode == clFlowCup::PAGE_SECOND) {
            cupSlideX = -640.0f * ((float)timer / 20.0f);
        } else {
            cupSlideX = 640.0f * ((float)timer / 20.0f);
        }
        if (timer <= 10) {
            frameSlideX = -640.0f * ((float)timer / 10.0f);
        }
        if (timer >= 20) {
            cupSlideX = 0.0f;
            frameSlideX = 0.0f;
            state = clFlowCup::STATE_SELECT;
            timer = 0;
            if (mode == clFlowCup::PAGE_FIRST) {
                cursor = 7;
                pageBack->SetupAnim(SPR_TAB_CUPSEL_O_LINE, 1, 0);
                pageTitle->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
                pageCaption->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 0, 0);
                pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
                pageCaption->Preload();
            } else {
                cursor = 0;
                pageBack->SetupAnim(SPR_TAB_CUPSEL_U_LINE, 1, 0);
                pageTitle->SetupAnim(SPR_TAB_CUPSEL_UBG, 1, 0);
                pageCaption->SetupAnim(SPR_TAB_TITLE_FONT016_2, 1, 0);
            }
        }
        base = 640.0f + cupSlideX;
        if (mode == clFlowCup::PAGE_FIRST) {
            base = -640.0f + cupSlideX;
        }
        for (i = 0; i < 8; i++) {
            slots[i].sprite->SetX(cupSlideX + g_cupIconIds[i].x);
            icons[i]->SetX(base + g_cupIconIds[i].x);
        }
        {
            float x = 322.0f + base;

            switchBack->SetX(x);
            switchTitle->SetX(x);
        }
        if (timer >= 10) {
            switchCaption->SetX(640.0f * ((float)(timer - 10) / 10.0f) + (-666.0f));
        } else {
            switchCaption->SetX(-666.0f);
        }
        break;
    }
    }
    if (pageCaption != 0) {
        pageCaption->SetX(-26.0f + frameSlideX);
        pageCaption->AdvanceAnim(0.0165f);
    }
    if (pageTitle != 0) {
        pageTitle->SetX(320.0f + cupSlideX);
        pageTitle->AdvanceAnim(0.0165f);
    }
    if (pageBack != 0) {
        pageBack->SetPos(322.0f + cupSlideX, 225.0f);
        pageBack->AdvanceAnim(0.0165f);
    }
    for (i = 0; i < 9; i++) {
        TickSlot(i);
    }
    if (banner != 0 && banner->AdvanceAnim(0.0165f) == 0) {
        if (bannerState == 0) {
            bannerState++;
            ShowCupBanner(bannerSel);
        }
        if (bannerState == 2) {
            delete banner;
            banner = 0;
            bannerState++;
        }
    }
    for (j = 0; j < 4; j++) {
        if (roundState[j] != -1) {
            ((&pairs[j].nextMark)[roundState[j]])->AdvanceAnim(0.0165f);
        }
    }
    if (message != 0) {
        message->AdvanceAnim(0.0165f);
    }
    if (arrowLeft != 0) {
        arrowLeft->AdvanceAnim(0.0165f);
    }
    if (arrowRight != 0) {
        arrowRight->AdvanceAnim(0.0165f);
    }
    return -1;
}

/* Draws the page, the cup tiles with the cursor's on top (and on the ura
 * page its star), the cup name, the round marks and the message; during a
 * page turn also the other page and its icons. */
void clFlowCup::Draw() {
    int i;
    int j;
    int k;

    if (pageTitle != 0) {
        pageTitle->Draw();
    }
    if (pageBack != 0) {
        pageBack->Draw();
    }
    if (banner != 0) {
        banner->Draw();
    }
    if (pageCaption != 0) {
        pageCaption->Draw();
    }
    for (i = 0; i < 9; i++) {
        if (i != cursor && slots[i].sprite != 0) {
            if (slots[i].sprite != 0) {
                slots[i].sprite->Draw();
            }
        }
    }
    if (state != clFlowCup::STATE_PAGE_TURN && cursor % 2 == 1) {
        DrawSide();
    }
    if (slots[cursor].sprite != 0) {
        slots[cursor].sprite->Draw();
        if (mode == clFlowCup::PAGE_SECOND) {
            SpriteAnimSample info;

            slots[cursor].sprite->Sample((int)g_cupIconIds[cursor].sub, &info);
            SprSlot_Create(RES_CARDINFO_URA_STAR, 5, 0, 0, 0);
            SprSlot_SetPos(info.x - 40.0f, 42.0f + info.y);
            SprSlot_SetScale(0.8f, 0.8f);
            SprSlot_SetColor(info.red, info.green, info.blue, info.alpha);
            SprSlot_Commit();
        }
    }
    if (state != clFlowCup::STATE_PAGE_TURN && cursor % 2 == 0) {
        DrawSide();
    }
    SprSlot_Create(g_cupNames[cursor].id0, 4, 0, 0, 0);
    SprSlot_SetPos(425.0f, 338.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(g_cupNames[cursor].id1, 4, 0, 0, 0);
    if (isEnglishVersion() == 0) {
        SprSlot_SetPos(g_cupNames[cursor].xJp, 338.0f);
    } else {
        SprSlot_SetPos(g_cupNames[cursor].xEn, 338.0f);
    }
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(RES_CUPSEL_ROUND_PROGRESS, 4, 0, 0, 0);
    SprSlot_SetPos(274.0f, 386.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, pairAlpha);
    SprSlot_Commit();
    for (j = 0; j < 4; j++) {
        if (roundState[j] != -1) {
            ((&pairs[j].nextMark)[roundState[j]])->Draw();
        }
    }
    if (message != 0) {
        message->Draw();
    }
    if (state == clFlowCup::STATE_PAGE_TURN) {
        switchTitle->Draw();
        switchBack->Draw();
        switchCaption->Draw();
        for (k = 0; k < 9; k++) {
            icons[k]->Draw();
        }
    }
}

/* -inline deferred emits functions in reverse order of definition: these two come first in .text. */

/* Plain helpers (not inline): each is generated on its own (in reverse source
 * order under -inline deferred), which is what puts their constants in the
 * target .sdata2 order, then inlined into its caller and stripped. */
void clFlowCup::StopTimer() {
    nextScene = FLOW_ROUND;
    timeLeft = -1.0f;
    PlayDecideSE();
}

void clFlowCup::CountDown() {
    timeLeft -= 1.0f / 60.0f;
}

/* Puts a cup tile's sprite on its animation, labels it and places it. The
 * last cup shows the next entry's label while it is still locked. */
inline void clFlowCup::ShowTile(CupSlot *slot, int index, int anim, float dy) {
    if (!slot->sprite) {
        slot->sprite = new Sprite(anim, 0, 0);
    } else {
        slot->sprite->SetupAnim(anim, 0, 0);
    }
    if (mode == clFlowCup::PAGE_FIRST && index == 7 && lastCupOpen == 0) {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index + 1].label);
    } else if (mode == clFlowCup::PAGE_SECOND && index == 7 && lastCupOpenSecond == 0) {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index + 1].label);
    } else {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index].label);
    }
    slot->sprite->SetAnimParam(RES_CUPSEL_NAME_YI, g_cupIconIds[index].sub);
    slot->sprite->Preload();
    slot->sprite->SetPos(g_cupIconIds[index].x, dy + g_cupIconIds[index].y);
}

/* Sets a cup tile's state (see TILE_*) and starts its animation; the
 * selected and chosen tiles stand 15 higher at full size. Returns 0 when
 * the tile is in the wrong state for it. */
int clFlowCup::SetTileState(int index, int state) {
    CupSlot *slot = &slots[index];
    if (state == TILE_APPEAR) {
        if (slot->state != TILE_NONE) {
            return 0;
        }
    } else {
        if (slot->state == TILE_NONE) {
            return 0;
        }
    }
    slot->state = state;
    slot->phase = 0;
    slot->ticks = 0;
    switch (state) {
    case TILE_APPEAR:
        ShowTile(slot, index, 52, 0.0f);
        slot->sprite->SetScale(0.7f);
        break;
    case TILE_UNSELECTED:
        ShowTile(slot, index, 384, 0.0f);
        slot->sprite->SetScale(0.7f);
        slot->sprite->SetLoop(1);
        break;
    case TILE_DISMISS:
        ShowTile(slot, index, 49, 0.0f);
        slot->sprite->SetScale(0.7f);
        break;
    case TILE_SELECTED:
        ShowTile(slot, index, 50, 15.0f);
        slot->sprite->SetScale(1.0f);
        slot->sprite->SetLoop(1);
        break;
    case TILE_CHOSEN:
        ShowTile(slot, index, 51, 15.0f);
        slot->sprite->SetScale(1.0f);
        break;
    case TILE_LEAVE:
        slot->sprite->SetLoop(0);
        break;
    }
    return 1;
}

/* What clFlowCup::TickSlot, which animates one cup icon, needs: clFlowCup and
 * the icon table g_cupIconIds. */
extern "C++" {
}
extern "C" {
extern CupIcon g_cupIconIds[];
}

static inline float InterpolateFigurePosition(float start, float delta, int ticks) {
    return start + delta * (float)ticks / 12.0f;
}

/* Steps a cup tile: APPEAR goes on to the idle loop, DISMISS frees it,
 * CHOSEN raises it and then moves it to the middle (320, 260) over 12
 * frames, LEAVE slides it off to the left over 12. */
unsigned char clFlowCup::TickSlot(int index) {
    CupSlot *slot = &slots[index];
    if (!slot->sprite) {
        return 0;
    }
    if (slot->sprite->AdvanceAnim(0.0165f) == 1) {
        return 1;
    }
    switch (slot->state) {
    case TILE_APPEAR:
        ShowTile(slot, index, 386, 0.0f);
        slot->sprite->SetScale(0.7f);
        slot->sprite->SetLoop(1);
        break;
    case TILE_DISMISS:
        delete slot->sprite;
        slot->state = TILE_NONE;
        slot->sprite = 0;
        return 0;
    case TILE_CHOSEN:
        if (slot->phase == 0) {
            if (!slot->sprite) {
                slot->sprite = new Sprite(SPR_TAB_CUPFIG_SEL_STD, 0, 0);
            } else {
                slot->sprite->SetupAnim(SPR_TAB_CUPFIG_SEL_STD, 0, 0);
            }
            if (mode == clFlowCup::PAGE_FIRST && index == 7 && !lastCupOpen) {
                slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index + 1].label);
            } else if (mode == clFlowCup::PAGE_SECOND && index == 7 && !lastCupOpenSecond) {
                slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index + 1].label);
            } else {
                slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index].label);
            }
            slot->sprite->SetAnimParam(RES_CUPSEL_NAME_YI, g_cupIconIds[index].sub);
            slot->sprite->Preload();
            slot->sprite->SetPos(g_cupIconIds[index].x, 15.0f + g_cupIconIds[index].y);
            slot->sprite->SetScale(1.0f);
            slot->phase++;
        } else if (slot->phase == 1) {
            float dx = 320.0f - g_cupIconIds[index].x;
            float dy = 260.0f - g_cupIconIds[index].y;
            slot->ticks++;
            float x = InterpolateFigurePosition(g_cupIconIds[index].x, dx, slot->ticks);
            float y = InterpolateFigurePosition(g_cupIconIds[index].y, dy, slot->ticks);
            slot->sprite->SetPos(x, y);
            if (slot->ticks >= 12) {
                slot->phase++;
            }
        }
        break;
    case TILE_LEAVE:
        slot->ticks++;
        slot->sprite->SetPos(320.0f - 640.0f * (float)slot->ticks / 12.0f, 260.0f);
        if (slot->ticks >= 12) {
            delete slot->sprite;
            slot->state = TILE_NONE;
            slot->sprite = 0;
        }
        return 0;
    case TILE_UNSELECTED:
    case TILE_SELECTED:
    default:
        break;
    }
    return 1;
}

/* Figure flow round availability, 801C64DC: which rounds of the cup page are
 * open. Under -inline deferred it is generated last, so it comes first in
 * .text. */
/* Cup labels and their page/completion variants form blocks of eight IDs. */
typedef enum {
    FIGURE_LABEL_CUP_FIRST = RES_TROPHY_1,
    FIGURE_LABEL_VARIANT_LAST = RES_TROPHY_3_RB
} FigureLabelId;
static inline FigureLabelId FigureLabel(clFlowCup *self) {
    int label = g_figureCupLabelIds[self->cursor];
    int page = self->mode == clFlowCup::PAGE_SECOND ? 8 : 0;
    return (FigureLabelId)(label + page);
}
/* Sets the course to the cursor's cup and works out its rounds: open (1),
 * the first locked one (0, shown as the next) and hidden (-1); then the
 * message shows the fourth round's label or the cup's. The argument is
 * not used. */
void clFlowCup::RefreshUnlocks(int) {
    unsigned char first;
    int i;
    int offset;
    if (cursor == 0) {
        SetCourseParams(CUP_YI, 0, 0, 0);
    }
    if (cursor == 1) {
        SetCourseParams(CUP_MR, 0, 0, 0);
    }
    if (cursor == 2) {
        SetCourseParams(CUP_DN, 0, 0, 0);
    }
    if (cursor == 3) {
        SetCourseParams(CUP_DK, 0, 0, 0);
    }
    if (cursor == 4) {
        SetCourseParams(CUP_WC, 0, 0, 0);
    }
    if (cursor == 5) {
        SetCourseParams(CUP_PC, 0, 0, 0);
    }
    if (cursor == 6) {
        SetCourseParams(CUP_KP, 0, 0, 0);
    }
    if (cursor == 7) {
        SetCourseParams(CUP_RB, 0, 0, 0);
    }
    unlockedRounds = 0;
    first = 1;
    offset = mode == clFlowCup::PAGE_SECOND ? 4 : 0;
    for (i = 0; i < 4; i++) {
        if (g_playerData.RoundIsUnlocked(i + offset)) {
            roundState[i] = 1;
            unlockedRounds++;
        } else if (first) {
            roundState[i] = 0;
            first = 0;
        } else {
            roundState[i] = -1;
        }
    }
    if (message) {
        if (g_playerData.RoundIsUnlocked(mode == clFlowCup::PAGE_FIRST ? 3 : 7) == 1) {
            *labelParam = 0x175c;
            *valueParam = FigureLabel(this) + 8;
        } else {
            *labelParam = 0x175b;
            *valueParam = g_figureCupLabelIds[cursor];
        }
    }
}

/* Generated first (see StopTimer): their constants open the pool. */
void clFlowCup::CreateBanner() {
    if (banner == 0) {
        bannerState = 0;
        bannerSel = 0;
        banner = new Sprite(SPR_ANI_CUPSEL_INFOBASE_START, 0, 0);
        banner->SetAnimParam(RES_CUPSEL_BANNER_YI, g_cupBannerIds[0]);
        banner->Preload();
        banner->SetPos(320.0f, 370.0f);
    }
}

static void TurnArrow(Sprite **arrow, float deg) {
    (*arrow)->rot = 0.017453292519943295 * deg;
    (*arrow)->SetScale(0.7f, 0.7f);
}
