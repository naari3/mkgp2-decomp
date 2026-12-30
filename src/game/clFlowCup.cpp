#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/sprite/Sprite.h"
#include "game/sprite/OptionalSprite.h"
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
#include "game/SpriteHandle.h"
#include "game/BootDispatcher.h"

/* The eight cup icons of a page, left to right; the last one stays closed
 * (lastCupOpen / lastCupOpenSecond) until earned. */
enum { CUPSLOT_LAST = 7 };

/* clFlowCup: the cup select page of the flow. Built with -inline deferred: the
 * functions are in reverse address order. */

/* The first trophy of each cup; the next trophy sheets are 8 and 16 on. */
extern const short g_figureCupLabelIds[8] = {
    RES_TROPHY_1, RES_TROPHY_1 + 1, RES_TROPHY_1 + 2, RES_TROPHY_1 + 3,
    RES_TROPHY_1 + 4, RES_TROPHY_1 + 5, RES_TROPHY_1 + 6, RES_TROPHY_1 + 7
};

struct CupName {
    short level;
    short name;
    float xJp;
    float xEn;
};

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

/* Fades the round marks and the message. */
inline void clFlowCup::SetMarkAlpha(float alpha) {
    marks[0].sprites[ROUND_MARK_NEXT]->alpha = alpha;
    marks[0].sprites[ROUND_MARK_OPEN]->alpha = alpha;
    marks[1].sprites[ROUND_MARK_NEXT]->alpha = alpha;
    marks[1].sprites[ROUND_MARK_OPEN]->alpha = alpha;
    marks[2].sprites[ROUND_MARK_NEXT]->alpha = alpha;
    marks[2].sprites[ROUND_MARK_OPEN]->alpha = alpha;
    marks[3].sprites[ROUND_MARK_NEXT]->alpha = alpha;
    marks[3].sprites[ROUND_MARK_OPEN]->alpha = alpha;
    message->alpha = alpha;
    markAlpha = alpha;
}

inline void clFlowCup::ShowCupBanner(int sel) {
    if (banner != 0 && bannerState == FLOWBANNER_SHOWN) {
        bannerSel = sel;
        banner->SetupAnim(SPR_TAB_CUPSEL_INFOBASE, 0, 0);
        banner->SetAnimParam(RES_CUPSEL_BANNER_YI, g_cupBannerIds[bannerSel]);
        banner->Preload();
        banner->SetLoop(1);
    }
}

static void TurnArrow(Sprite *&arrow, float deg);

/* Refreshes the cup's rounds and puts the page arrows beside the cursor:
 * the left one hides on the first cup of the first page, the right one on
 * the last cup unless the ura page is open, and on cup 6 while the last
 * cup is still locked. */
inline void clFlowCup::UpdateSides() {
    RefreshUnlocks(cursor);
    showArrowLeft = 0;
    Sprite *arrow = arrowLeft;
    if (arrow != 0) {
        arrow->SetPos(g_cupArrowPositions[cursor].x0, g_cupArrowPositions[cursor].y0);
        TurnArrow(arrowLeft, g_cupArrowPositions[cursor].rot0);
        if (cursor != 0 || mode == PAGE_SECOND) {
            showArrowLeft = 1;
        }
    }
    showArrowRight = 0;
    arrow = arrowRight;
    if (arrow != 0) {
        arrow->SetPos(g_cupArrowPositions[cursor].x1, g_cupArrowPositions[cursor].y1);
        TurnArrow(arrowRight, g_cupArrowPositions[cursor].rot1);
        if (cursor != CUPSLOT_LAST) {
            showArrowRight = 1;
        }
        if (mode == PAGE_FIRST && PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
            showArrowRight = 1;
        }
        if (mode == PAGE_FIRST && cursor == CUPSLOT_LAST - 1 && lastCupOpen == 0) {
            showArrowRight = 0;
        }
        if (mode == PAGE_SECOND && cursor == CUPSLOT_LAST - 1 && lastCupOpenSecond == 0) {
            showArrowRight = 0;
        }
    }
}

inline int clFlowCup::GetRound() {
    int round = 0;
    if (mode == PAGE_SECOND) {
        round = 4;
    }
    return round;
}

/* Loads the pictures the cup select shows. */
static inline void PreloadTextures() {
    PreloadResource(g_cupNames[0].level);
    PreloadResource(g_cupNames[0].name);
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
}

/* The state before the screen opens; the ura page is first once it is
 * unlocked. */
inline void clFlowCup::ResetState() {
    cursor = 0;
    nextScene = -1;
    state = STATE_OPEN;
    advance = 0;
    timer = 0;
    pageBack = 0;
    banner = 0;
    bannerState = FLOWBANNER_OPENING;
    message = 0;
    unlockedRounds = 0;
    showPageBack = 0;
    markAlpha = 0.0f;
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
}

/* The marks of the four rounds under the cups. */
inline void clFlowCup::CreateRoundMarks() {
    marks[0].sprites[ROUND_MARK_NEXT] = new Sprite(SPR_TAB_CUPSEL_R_1, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[1].sprites[ROUND_MARK_NEXT] = new Sprite(SPR_TAB_CUPSEL_R_2, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[2].sprites[ROUND_MARK_NEXT] = new Sprite(SPR_TAB_CUPSEL_R_3, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[3].sprites[ROUND_MARK_NEXT] = new Sprite(SPR_TAB_CUPSEL_R_4, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[0].sprites[ROUND_MARK_OPEN] = new Sprite(SPR_TAB_CUPSEL_R_C1, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[1].sprites[ROUND_MARK_OPEN] = new Sprite(SPR_TAB_CUPSEL_R_C2, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[2].sprites[ROUND_MARK_OPEN] = new Sprite(SPR_TAB_CUPSEL_R_C3, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    marks[3].sprites[ROUND_MARK_OPEN] = new Sprite(SPR_TAB_CUPSEL_R_C4, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (int i = 0; i < 4; i++) {
        roundState[i] = ROUND_MARK_HIDDEN;
    }
}

/* The page's title and caption, and the ones that slide in when it is
 * turned. */
inline void clFlowCup::CreatePage() {
    switchBack = new Sprite(SPR_TAB_CUPSEL_U_LINE, 1, 962.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchTitle = new Sprite(SPR_TAB_CUPSEL_UBG, 1, 960.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchCaption = new Sprite(SPR_TAB_TITLE_FONT016_2, 0, -666.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    if (mode == PAGE_SECOND) {
        pageTitle = new Sprite(SPR_ANI_CUPSEL_UBG_START, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(SPR_TAB_TITLE_FONT016_2, 0, -26.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        pageTitle = new Sprite(SPR_ANI_CUPSEL_OBG_START, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(SPR_ANI_TITLE_FONT_START, 0, -26.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
    }
}

/* Nothing in the nine cups' places yet. */
inline void clFlowCup::ResetSlots() {
    for (int i = 0; i < 9; i++) {
        slots[i].state = TILE_NONE;
        slots[i].phase = 0;
        slots[i].ticks = 0;
        slots[i].sprite = 0;
    }
}

/* Opens the cup select screen. The first page's last cup is open once
 * all cups are complete, the second page's once the last round (index 7) of
 * seven cups is cleared; without a card both are. */
clFlowCup::clFlowCup() {
    int count;
    SpriteSystem_EnsureInit();
    PCBComm_PackAndTriggerCardSnapshot();
    SetSyncTarget(FLOW_CUP);
    PreloadTextures();
    ResetSlots();
    ResetState();
    lastCupOpen = g_allCupsComplete[g_ccClass];
    if (mode == PAGE_SECOND) {
        lastCupOpen = 1;
    }
    {
        PlayerData *player = &g_playerData;
        int n = 0;
        for (int k = 1; k < 9; k++) {
            if (player->HasReachedRound(g_ccClass, k, 7) == 1) {
                n++;
            }
        }
        count = n;
    }
    lastCupOpenSecond = count >= 7;
    if (!IsCardPlayAvailable()) {
        lastCupOpen = lastCupOpenSecond = 1;
    }
    CreateRoundMarks();
    message = new Sprite(SPR_TAB_TROPHY, 1, 553.0f, 370.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    labelParam = message->FindParam(RES_CUPSEL_LAUREL_BLUE);
    valueParam = message->FindParam(RES_TROPHY_1_MR);
    RefreshUnlocks(cursor);
    for (int k = 0; k < 9; k++) {
        icons[k] = new Sprite(SPR_TAB_CUPFIG_NONSEL_STD, 1, 0);
        icons[k]->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[k].label);
        icons[k]->SetPos(640.0f + g_cupIconIds[k].x, g_cupIconIds[k].y);
        icons[k]->SetScale(0.7f);
    }
    CreatePage();
    MenuInput_Enable();
    InitBGM();
    FlowTimer_Set(-1.0f);
    SetupBgSprites(1);
    CreateBanner();
    InitRumbleController(1);
}

clFlowCup::~clFlowCup() {
    DestroyRumbleController();
    g_roundIndex = GetRound();
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    ReleaseResource(g_cupNames[0].name);
    ReleaseResource(g_cupNames[0].level);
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
    for (int i = 0; i < 9; i++) {
        delete slots[i].sprite;
        delete icons[i];
    }
    for (int j = 0; j < 4; j++) {
        delete marks[j].sprites[ROUND_MARK_NEXT];
        delete marks[j].sprites[ROUND_MARK_OPEN];
    }
    SpriteSystem_ReleaseResources();
}

/* How the first and the second page of cups look: line, title and caption. */
static inline void SetFirstPage(Sprite *&back, Sprite *&title, Sprite *&caption) {
    back->SetupAnim(SPR_TAB_CUPSEL_O_LINE, 1, 0);
    title->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
    caption->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 1, 0);
    caption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
}

static inline void SetSecondPage(Sprite *&back, Sprite *&title, Sprite *&caption) {
    back->SetupAnim(SPR_TAB_CUPSEL_U_LINE, 1, 0);
    title->SetupAnim(SPR_TAB_CUPSEL_UBG, 1, 0);
    caption->SetupAnim(SPR_TAB_TITLE_FONT016_2, 1, 0);
}

/* The same without the line. */
static inline void SetFirstTitle(Sprite *&title, Sprite *&caption) {
    title->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
    caption->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 1, 0);
    caption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
}

static inline void SetSecondTitle(Sprite *&title, Sprite *&caption) {
    title->SetupAnim(SPR_TAB_CUPSEL_UBG, 1, 0);
    caption->SetupAnim(SPR_TAB_TITLE_FONT016_2, 1, 0);
}

/* Slides the other page in, with the cursor on `cursor`. */
inline void clFlowCup::TurnPage(int mode, int cursor) {
    this->mode = mode;
    this->cursor = cursor;
    state = STATE_PAGE_TURN;
    timer = 0;
}

/* A sprite that moves with the page. */
static inline void TickSliding(Sprite *&sprite, float x, const float &slide) {
    if (sprite != 0) {
        sprite->SetX(x + slide);
        sprite->AdvanceAnim(0.0165f);
    }
}

/* The cup banner opens, stays and closes. */
inline void clFlowCup::TickBanner() {
    if (banner != 0 && banner->AdvanceAnim(0.0165f) == 0) {
        if (bannerState == FLOWBANNER_OPENING) {
            bannerState++;
            ShowCupBanner(bannerSel);
        }
        if (bannerState == FLOWBANNER_CLOSING) {
            delete banner;
            banner = 0;
            bannerState++;
        }
    }
}

/* A second after the choice, closes the tile, the guide and the banner. */
inline void clFlowCup::TickDecided() {
    if (timer == 60) {
        SetTileState(cursor, TILE_LEAVE);
        FlowGuide_Close();
        if (banner != 0 && bannerState == FLOWBANNER_SHOWN) {
            bannerState = FLOWBANNER_CLOSING;
            banner->SetupAnim(SPR_ANI_CUPSEL_INFOBASE_END, 0, 0);
            banner->SetAnimParam(RES_CUPSEL_BANNER_YI, g_cupBannerIds[bannerSel]);
            banner->Preload();
        }
        showPageBack = 0;
        timer = 0;
        advance = 1;
        SetRumbleOutput(0, 0);
    }
}

/* A cup is chosen by the button or when the time is over. */
inline void clFlowCup::CheckDecide() {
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
}

/* The wheel moves the cursor; past either end the page turns. */
inline void clFlowCup::MoveCursor() {
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
        cursor += input->dir;
        if (cursor > CUPSLOT_LAST - 1) {
            if (mode == PAGE_FIRST && lastCupOpen == 0) {
                cursor = CUPSLOT_LAST - 1;
            }
            if (mode == PAGE_SECOND && lastCupOpenSecond == 0) {
                cursor = CUPSLOT_LAST - 1;
            }
        }
        if (cursor > CUPSLOT_LAST) {
            cursor = CUPSLOT_LAST;
            if (mode == PAGE_FIRST &&
                PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
                SetSecondPage(switchBack, switchTitle, switchCaption);
                TurnPage(PAGE_SECOND, 0);
            }
        }
        if (cursor < 0) {
            cursor = 0;
            if (mode == PAGE_SECOND) {
                SetFirstPage(switchBack, switchTitle, switchCaption);
                TurnPage(PAGE_FIRST, 7);
            }
        }
    }
}

/* Everything is in place: the arrows show and the clock starts. */
inline void clFlowCup::StartSelection() {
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

/* The line behind the cups of this page. */
inline void clFlowCup::CreatePageBack() {
    if (mode == PAGE_SECOND) {
        pageBack = new Sprite(SPR_TAB_CUPSEL_U_LINE, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        pageBack = new Sprite(SPR_TAB_CUPSEL_O_LINE, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
}

/* The new page is in place: back to the choice, on the cup next to the turn. */
inline void clFlowCup::FinishPageTurn() {
    cupSlideX = 0.0f;
    frameSlideX = 0.0f;
    state = STATE_SELECT;
    timer = 0;
    if (mode == PAGE_FIRST) {
        cursor = CUPSLOT_LAST;
        pageBack->SetupAnim(SPR_TAB_CUPSEL_O_LINE, 1, 0);
        pageTitle->SetupAnim(SPR_TAB_CUPSEL_OBG, 1, 0);
        pageCaption->SetupAnim(SPR_TAB_TITLE_FONT_LOOP, 0, 0);
        pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
        pageCaption->Preload();
    } else {
        cursor = 0;
        SetSecondPage(pageBack, pageTitle, pageCaption);
    }
}

/* Places the cups of the old page and, one screen beside them, the new page. */
inline void clFlowCup::PlaceIcons() {
    float base = 640.0f + cupSlideX;
    if (mode == PAGE_FIRST) {
        base = -640.0f + cupSlideX;
    }
    for (int i = 0; i < 8; i++) {
        slots[i].sprite->SetX(cupSlideX + g_cupIconIds[i].x);
        icons[i]->SetX(base + g_cupIconIds[i].x);
    }
    {
        float x = 322.0f + base;

        switchBack->SetX(x);
        switchTitle->SetX(x);
    }
}

/* The new caption comes in during the second half. */
inline void clFlowCup::SlideCaption() {
    if (timer >= 10) {
        switchCaption->SetX(640.0f * ((float)(timer - 10) / 10.0f) + (-666.0f));
    } else {
        switchCaption->SetX(-666.0f);
    }
}

/* The page turns in 20 frames. */
inline void clFlowCup::TickPageTurn() {
    if (mode == PAGE_SECOND) {
        cupSlideX = -640.0f * ((float)timer / 20.0f);
    } else {
        cupSlideX = 640.0f * ((float)timer / 20.0f);
    }
    if (timer <= 10) {
        frameSlideX = -640.0f * ((float)timer / 10.0f);
    }
    if (timer >= 20) {
        FinishPageTurn();
    }
    PlaceIcons();
    SlideCaption();
}

/* Goes from the opening animation to the page's title. */
inline void clFlowCup::ShowPageTitle() {
    if (mode == PAGE_SECOND) {
        SetSecondTitle(pageTitle, pageCaption);
    } else {
        SetFirstTitle(pageTitle, pageCaption);
    }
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
    RumbleUpdate();
    if (advance != 0) {
        state++;
        advance = 0;
    }
    timer++;
    switch (state) {
    case STATE_OPEN:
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
            ShowPageTitle();
        }
        if (timer == 40) {
            CreatePageBack();
            showPageBack = 1;
        }
        if (timer == 60) {
            StartSelection();
        }
        if (timer >= 18 && timer <= 30) {
            SetMarkAlpha(((float)timer - 18.0f) / 12.0f);
        }
        break;
    case STATE_SELECT: {
        int prev = cursor;

        MoveCursor();
        if (prev != cursor) {
            SetTileState(prev, TILE_UNSELECTED);
            SetTileState(cursor, TILE_SELECTED);
            ShowCupBanner(cursor);
            UpdateSides();
            PlaySelectChangeSE();
        }
        int chosen = nextScene;
        switch (chosen) {
        case -1:
            CountDown();
            GetInputManager()->GetPlayer(0);
            CheckDecide();
            FlowTimer_Set(timeLeft);
            chosen = nextScene;
            break;
        }
        if (chosen != -1) {
            for (int i = 0; i < 9; i++) {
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
    case STATE_DECIDED:
        TickDecided();
        break;
    case STATE_CLOSE:
        if (timer <= 10) {
            SetMarkAlpha(1.0f - (float)timer / 10.0f);
            frameSlideX = -640.0f * ((float)timer / 10.0f);
        }
        if (timer >= 22 && banner == 0) {
            return nextScene;
        }
        break;
    case STATE_PAGE_TURN: {
        TickPageTurn();
        break;
    }
    }
    TickSliding(pageCaption, -26.0f, frameSlideX);
    TickSliding(pageTitle, 320.0f, cupSlideX);
    if (pageBack != 0) {
        pageBack->SetPos(322.0f + cupSlideX, 225.0f);
        pageBack->AdvanceAnim(0.0165f);
    }
    for (int i = 0; i < 9; i++) {
        TickSlot(i);
    }
    TickBanner();
    for (int j = 0; j < 4; j++) {
        if (roundState[j] != ROUND_MARK_HIDDEN) {
            marks[j].sprites[roundState[j]]->AdvanceAnim(0.0165f);
        }
    }
    AdvanceSprite(message);
    AdvanceSprite(arrowLeft);
    AdvanceSprite(arrowRight);
    return -1;
}

/* The chosen cup over the others, with a star on the second page. */
inline void clFlowCup::DrawChosenCup() {
    if (slots[cursor].sprite != 0) {
        slots[cursor].sprite->Draw();
        if (mode == PAGE_SECOND) {
            SpriteAnimSample info;

            slots[cursor].sprite->Sample(g_cupIconIds[cursor].sub, &info);
            SprSlot_Create(RES_CARDINFO_URA_STAR, 5, 0, 0, 0);
            SprSlot_SetPos(info.x - 40.0f, 42.0f + info.y);
            SprSlot_SetScale(0.8f, 0.8f);
            SprSlot_SetColor(info.red, info.green, info.blue, info.alpha);
            SprSlot_Commit();
        }
    }
}

/* Draws the page, the cup tiles with the cursor's on top (and on the ura
 * page its star), the cup name, the round marks and the message; during a
 * page turn also the other page and its icons. */
void clFlowCup::Draw() {
    DrawSprite(pageTitle);
    DrawSprite(pageBack);
    DrawSprite(banner);
    DrawSprite(pageCaption);
    for (int i = 0; i < 9; i++) {
        if (i != cursor && slots[i].sprite != 0) {
            DrawSprite(slots[i].sprite);
        }
    }
    if (state != STATE_PAGE_TURN && cursor % 2 == 1) {
        DrawSide();
    }
    DrawChosenCup();
    if (state != STATE_PAGE_TURN && cursor % 2 == 0) {
        DrawSide();
    }
    SprSlot_Create(g_cupNames[cursor].level, 4, 0, 0, 0);
    SprSlot_SetPos(425.0f, 338.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, markAlpha);
    SprSlot_Commit();
    SprSlot_Create(g_cupNames[cursor].name, 4, 0, 0, 0);
    if (isEnglishVersion() == 0) {
        SprSlot_SetPos(g_cupNames[cursor].xJp, 338.0f);
    } else {
        SprSlot_SetPos(g_cupNames[cursor].xEn, 338.0f);
    }
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, markAlpha);
    SprSlot_Commit();
    SprSlot_Create(RES_CUPSEL_ROUND_PROGRESS, 4, 0, 0, 0);
    SprSlot_SetPos(274.0f, 386.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, markAlpha);
    SprSlot_Commit();
    for (int j = 0; j < 4; j++) {
        if (roundState[j] != ROUND_MARK_HIDDEN) {
            marks[j].sprites[roundState[j]]->Draw();
        }
    }
    DrawSprite(message);
    if (state == STATE_PAGE_TURN) {
        switchTitle->Draw();
        switchBack->Draw();
        switchCaption->Draw();
        for (int k = 0; k < 9; k++) {
            icons[k]->Draw();
        }
    }
}

/* -inline deferred emits functions in reverse order of definition: these two
 * come first in .text. */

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
    if (mode == PAGE_FIRST && index == CUPSLOT_LAST && lastCupOpen == 0) {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index + 1].label);
    } else if (mode == PAGE_SECOND && index == CUPSLOT_LAST && lastCupOpenSecond == 0) {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index + 1].label);
    } else {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YI, g_cupIconIds[index].label);
    }
    slot->sprite->SetAnimParam(RES_CUPSEL_NAME_YI, g_cupIconIds[index].sub);
    slot->sprite->Preload();
    slot->sprite->SetPos(g_cupIconIds[index].x, dy + g_cupIconIds[index].y);
}

/* Sets a cup tile's state (see TILE_*) and starts its animation; the
 * selected and chosen tiles stand 15 lower at full size. Returns 0 when
 * the tile is in the wrong state for it. */
int clFlowCup::SetTileState(int index, int state) {
    CupSlot *slot = &slots[index];
    if (state == TILE_APPEAR) {
        if (slot->state != TILE_NONE) {
            return 0;
        }
    } else if (slot->state == TILE_NONE) {
        return 0;
    }
    slot->state = state;
    slot->phase = 0;
    slot->ticks = 0;
    switch (state) {
    case TILE_APPEAR:
        ShowTile(slot, index, SPR_ANI_CUPFIG_START, 0.0f);
        slot->sprite->SetScale(0.7f);
        break;
    case TILE_UNSELECTED:
        ShowTile(slot, index, SPR_TAB_CUPFIG_NONSEL_STD, 0.0f);
        slot->sprite->SetScale(0.7f);
        slot->sprite->SetLoop(1);
        break;
    case TILE_DISMISS:
        ShowTile(slot, index, SPR_ANI_CUPFIG_NONSEL_END, 0.0f);
        slot->sprite->SetScale(0.7f);
        break;
    case TILE_SELECTED:
        ShowTile(slot, index, SPR_ANI_CUPFIG_SEL_LOOP, 15.0f);
        slot->sprite->SetScale(1.0f);
        slot->sprite->SetLoop(1);
        break;
    case TILE_CHOSEN:
        ShowTile(slot, index, SPR_ANI_CUPFIG_SEL_OK, 15.0f);
        slot->sprite->SetScale(1.0f);
        break;
    case TILE_LEAVE:
        slot->sprite->SetLoop(0);
        break;
    }
    return 1;
}

static inline float InterpolateFigurePosition(float start, float delta, int ticks) {
    return start + delta * (float)ticks / 12.0f;
}

/* Takes the tile off the screen. */
inline void CupSlot::Free() {
    delete sprite;
    state = TILE_NONE;
    sprite = 0;
}

/* Steps a cup tile: APPEAR goes on to the idle loop, DISMISS frees it,
 * CHOSEN stops its animation and then moves it to the middle (320, 260) over 12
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
        ShowTile(slot, index, SPR_TAB_CUPFIG_STD, 0.0f);
        slot->sprite->SetScale(0.7f);
        slot->sprite->SetLoop(1);
        break;
    case TILE_DISMISS:
        slot->Free();
        return 0;
    case TILE_CHOSEN:
        if (slot->phase == CupSlot::CHOSEN_RAISE) {
            ShowTile(slot, index, SPR_TAB_CUPFIG_SEL_STD, 15.0f);
            slot->sprite->SetScale(1.0f);
            slot->phase++;
        } else if (slot->phase == CupSlot::CHOSEN_MOVE) {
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
            slot->Free();
        }
        return 0;
    case TILE_UNSELECTED:
    case TILE_SELECTED:
    default:
        break;
    }
    return 1;
}

/* The laurel: gold with the gold trophy from the page's last round on. */
inline void clFlowCup::RefreshLaurel() {
    if (message) {
        /* Gold from the page's last round on, with the gold trophy. */
        if (g_playerData.RoundIsUnlocked(mode == PAGE_FIRST ? ROUND_INDEX_LAST_NORMAL : ROUND_INDEX_LAST) == 1) {
            *labelParam = RES_CUPSEL_LAUREL_GOLD;
            *valueParam = g_figureCupLabelIds[cursor] + 8 + (mode == PAGE_SECOND ? 8 : 0);
        } else {
            *labelParam = RES_CUPSEL_LAUREL_BLUE;
            *valueParam = g_figureCupLabelIds[cursor];
        }
    }
}

/* Sets the course to the cursor's cup and works out its rounds: open (1),
 * the first locked one (0, shown as the next) and hidden (-1); then the
 * message shows the fourth round's label or the cup's. The argument is
 * not used. */
void clFlowCup::RefreshUnlocks(int) {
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
    unsigned char first = 1;
    int offset = mode == PAGE_SECOND ? 4 : 0;
    for (int i = 0; i < 4; i++) {
        if (g_playerData.RoundIsUnlocked(i + offset)) {
            roundState[i] = ROUND_MARK_OPEN;
            unlockedRounds++;
        } else if (first) {
            roundState[i] = ROUND_MARK_NEXT;
            first = 0;
        } else {
            roundState[i] = ROUND_MARK_HIDDEN;
        }
    }
    RefreshLaurel();
}

/* Generated first (see StopTimer): their constants open the pool. */
void clFlowCup::CreateBanner() {
    if (banner == 0) {
        bannerState = FLOWBANNER_OPENING;
        bannerSel = 0;
        banner = new Sprite(SPR_ANI_CUPSEL_INFOBASE_START, 0, 0);
        banner->SetAnimParam(RES_CUPSEL_BANNER_YI, g_cupBannerIds[0]);
        banner->Preload();
        banner->SetPos(320.0f, 370.0f);
    }
}

static void TurnArrow(Sprite *&arrow, float deg) {
    arrow->rot = 0.017453292519943295 * deg;
    arrow->SetScale(0.7f, 0.7f);
}
