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
#include "game/GameIds.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/clMenuInput.h"

#include "game/types/Sprite.h"

#include "game/types/CupSide.h"
#include "game/types/PlayerData.h"

#include "game/types/clFlowProcess.h"

#include "game/types/clFlowCup.h"
#include "game/types/SpriteAnimSample.h"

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
    if (this->arrowLeft != 0 && this->showArrowLeft != 0) {
        this->arrowLeft->Draw();
    }
    if (this->arrowRight != 0 && this->showArrowRight != 0) {
        this->arrowRight->Draw();
    }
}

CupIcon g_cupIconIds[10] = {
    { 0x1777, 0x1780, 90.0f, 185.0f },
    { 0x1778, 0x1781, 161.0f, 263.0f },
    { 0x1779, 0x1782, 221.0f, 185.0f },
    { 0x177A, 0x1783, 292.0f, 263.0f },
    { 0x177B, 0x1784, 353.0f, 185.0f },
    { 0x177C, 0x1785, 424.0f, 263.0f },
    { 0x177D, 0x1786, 484.0f, 185.0f },
    { 0x177E, 0x1787, 555.0f, 263.0f },
    { 0x177F, 0x1787, 555.0f, 263.0f },
    { 0, 0, 0.0f, 0.0f },
};

short g_cupMusicIds[10] = {
    0x1744, 0x1745, 0x1746, 0x1747, 0x1748, 0x1749, 0x174A, 0x174B, 0, 0,
};

CupName g_cupNames[9] = {
    { 0x1758, 0x1729, 127.0f, 142.0f },
    { 0x1758, 0x172A, 117.0f, 137.0f },
    { 0x1759, 0x172B, 137.0f, 157.0f },
    { 0x1759, 0x172C, 102.0f, 102.0f },
    { 0x1759, 0x172D, 117.0f, 137.0f },
    { 0x175A, 0x172E, 132.0f, 152.0f },
    { 0x175A, 0x172F, 112.0f, 152.0f },
    { 0x175A, 0x1730, 132.0f, 162.0f },
    { 0, 0, 0.0f, 0.0f },
};

#include "game/SpriteGroupCreate.h"
#include "game/PCBCheck.h"
#include "game/clGame.h"
#include "game/PlayerDataCard.h"

/* === clFlowCup::Update === */
struct InputManager;
#include "game/InputMgr.h"
#include "game/types/clMenuInput.h"
#include "game/PlayerData_IsUraUnlocked.h"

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
extern short g_cupMusicIds[];

inline void clFlowCup::SetPairAlpha(float a) {
    this->pairs[0].nextMark->alpha = a;
    this->pairs[0].openMark->alpha = a;
    this->pairs[1].nextMark->alpha = a;
    this->pairs[1].openMark->alpha = a;
    this->pairs[2].nextMark->alpha = a;
    this->pairs[2].openMark->alpha = a;
    this->pairs[3].nextMark->alpha = a;
    this->pairs[3].openMark->alpha = a;
    this->message->alpha = a;
    this->pairAlpha = a;
}

inline void clFlowCup::PlayCupMusic(int sel) {
    if (this->music != 0 && this->musicState == 1) {
        this->musicSel = sel;
        this->music->SetupAnim(0x183, 0, 0);
        this->music->SetAnimParam(RES_CUPSEL_BANNER_YOSHI, g_cupMusicIds[this->musicSel]);
        this->music->Preload();
        this->music->SetLoop(1);
    }
}

inline void Sprite::SetX(float x) {
    this->x = x;
}


static void TurnArrow(Sprite **arrow, float deg);
static void CreateMusic(clFlowCup *self);
static void CountDown(clFlowCup *self);
static void StopTimer(clFlowCup *self);

inline void clFlowCup::UpdateSides() {
    Sprite *spr;

    this->RefreshUnlocks(this->cursor);
    this->showArrowLeft = 0;
    spr = this->arrowLeft;
    if (spr != 0) {
        spr->SetPos(g_cupArrowPositions[this->cursor].x0, g_cupArrowPositions[this->cursor].y0);
        TurnArrow(&this->arrowLeft, g_cupArrowPositions[this->cursor].rot0);
        if (this->cursor != 0 || this->mode == clFlowCup::PAGE_SECOND) {
            this->showArrowLeft = 1;
        }
    }
    this->showArrowRight = 0;
    spr = this->arrowRight;
    if (spr != 0) {
        { float x = g_cupArrowPositions[this->cursor].x1; spr->SetPos(x, g_cupArrowPositions[this->cursor].y1); }
        TurnArrow(&this->arrowRight, g_cupArrowPositions[this->cursor].rot1);
        if (this->cursor != 7) {
            this->showArrowRight = 1;
        }
        if (this->mode == clFlowCup::PAGE_FIRST && PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
            this->showArrowRight = 1;
        }
        if (this->mode == clFlowCup::PAGE_FIRST && this->cursor == 6 && this->lastCupOpen == 0) {
            this->showArrowRight = 0;
        }
        if (this->mode == clFlowCup::PAGE_SECOND && this->cursor == 6 && this->lastCupOpenSecond == 0) {
            this->showArrowRight = 0;
        }
    }
}

inline int clFlowCup::GetRound() {
    int round = 0;
    if (this->mode == clFlowCup::PAGE_SECOND) {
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
    PreloadResource(RES_CUPSEL_ICON_YOSHI);
    PreloadResource(RES_CUPSEL_ICON_GLOW);
    PreloadResource(RES_ROUND_1);
    PreloadResource(RES_ROUND_1_GLOW);
    PreloadResource(RES_ROUND_BANNER_YOSHI);
    PreloadResource(RES_ROUND_BANNER_GLOW);
    PreloadResource(RES_CUPSEL_NAME_YOSHI);
    PreloadResource(RES_CUPSEL_NAME_GLOW);
    PreloadResource(RES_CUPSEL_BANNER_YOSHI);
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
    music = 0;
    musicState = 0;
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
    pairs[0].nextMark = new Sprite(0x186, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].nextMark = new Sprite(0x187, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].nextMark = new Sprite(0x188, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].nextMark = new Sprite(0x189, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[0].openMark = new Sprite(0x18A, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].openMark = new Sprite(0x18B, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].openMark = new Sprite(0x18C, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].openMark = new Sprite(0x18D, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        roundState[i] = -1;
    }
    message = new Sprite(0x1DE, 1, 553.0f, 370.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    labelParam = message->FindParam(0x175B);
    valueParam = message->FindParam(0x1EA3);
    this->RefreshUnlocks(cursor);
    for (int k = 0; k < 9; k++) {
        icons[k] = new Sprite(0x180, 1, 0);
        icons[k]->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[k].label);
        icons[k]->SetPos(640.0f + g_cupIconIds[k].x, g_cupIconIds[k].y);
        icons[k]->SetScale(0.7f);
    }
    switchBack = new Sprite(0x18F, 1, 962.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchTitle = new Sprite(0x18E, 1, 960.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchCaption = new Sprite(0x1C7, 0, -666.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    if (mode == clFlowCup::PAGE_SECOND) {
        pageTitle = new Sprite(0x3A, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(0x1C7, 0, -26.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        pageTitle = new Sprite(0x38, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(0xC8, 0, -26.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
    }
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    InitBGM();
    FlowTimer_Set(-1.0f);
    SetupBgSprites(1);
    CreateMusic(this);
    InitRumbleController(1);
}

clFlowCup::~clFlowCup() {
    int round;
    int i;
    int j;

    DestroyRumbleController();
    g_roundIndex = GetRound();
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    ReleaseResource(g_cupNames[0].id1);
    ReleaseResource(g_cupNames[0].id0);
    delete this->arrowLeft;
    delete this->arrowRight;
    delete this->pageBack;
    delete this->pageTitle;
    delete this->pageCaption;
    delete this->message;
    delete this->music;
    delete this->switchBack;
    delete this->switchTitle;
    delete this->switchCaption;
    for (i = 0; i < 9; i++) {
        delete this->slots[i].sprite;
        delete this->icons[i];
    }
    for (j = 0; j < 4; j++) {
        delete this->pairs[j].nextMark;
        delete this->pairs[j].openMark;
    }
    SpriteSystem_ReleaseResources();
}

/* One frame of the cup select: STATE_OPEN brings the eight cup tiles in one
 * after another and at frame 60 starts the timer, arrows and lamp;
 * STATE_SELECT moves the choice with the wheel (the eighth cup only once it
 * is open; past the last cup of the first page to the second, ura, page once
 * the class's ura rounds are open, and back) and plays the cup's music, and a
 * press or the time running out sets the course parameters of the cup;
 * STATE_DECIDED leaves the chosen tile at frame 60; STATE_CLOSE slides the
 * frame out and returns the next scene once the music banner is gone;
 * STATE_PAGE_TURN slides the pages over 20 frames. Returns -1 until then. */
int clFlowCup::Update() {
    int i;
    int j;

    RumbleUpdate();
    if (this->advance != 0) {
        this->state++;
        this->advance = 0;
    }
    this->timer++;
    switch (this->state) {
    case clFlowCup::STATE_OPEN:
        if (this->timer == 1) {
            this->SetTileState(0, TILE_APPEAR);
        }
        if (this->timer == 6) {
            this->SetTileState(1, TILE_APPEAR);
        }
        if (this->timer == 10) {
            this->SetTileState(2, TILE_APPEAR);
        }
        if (this->timer == 14) {
            this->SetTileState(3, TILE_APPEAR);
        }
        if (this->timer == 18) {
            this->SetTileState(4, TILE_APPEAR);
        }
        if (this->timer == 20) {
            this->SetTileState(5, TILE_APPEAR);
        }
        if (this->timer == 22) {
            this->SetTileState(6, TILE_APPEAR);
        }
        if (this->timer == 26) {
            this->SetTileState(7, TILE_APPEAR);
        }
        if (this->timer == 30) {
            if (this->mode == clFlowCup::PAGE_SECOND) {
                this->pageTitle->SetupAnim(0x18E, 1, 0);
                this->pageCaption->SetupAnim(0x1C7, 1, 0);
            } else {
                this->pageTitle->SetupAnim(0x184, 1, 0);
                this->pageCaption->SetupAnim(0x1DD, 1, 0);
                this->pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
            }
        }
        if (this->timer == 40) {
            if (this->mode == clFlowCup::PAGE_SECOND) {
                this->pageBack = new Sprite(0x18F, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            } else {
                this->pageBack = new Sprite(0x185, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            }
            this->showPageBack = 1;
        }
        if (this->timer == 60) {
            this->arrowLeft = new Sprite(0x9C, 1, 0);
            this->arrowRight = new Sprite(0x9C, 1, 0);
            this->arrowLeft->SetLoop(1);
            this->arrowRight->SetLoop(1);
            this->SetTileState(this->cursor, TILE_SELECTED);
            UpdateSides();
            FlowTimer_Set(this->timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            this->advance = 1;
            SetRumbleOutput(0, 1);
        }
        if (this->timer >= 18 && this->timer <= 30) {
            SetPairAlpha(((float)this->timer - 18.0f) / 12.0f);
        }
        break;
    case clFlowCup::STATE_SELECT: {
        int prev = this->cursor;
        int st;

        if (teSingleton<clMenuInput>::GetInstance() != 0) {
            {
                clMenuInput *st = teSingleton<clMenuInput>::GetInstance();
                this->cursor += st->dir;
            }
            if (this->cursor > 6) {
                if (this->mode == clFlowCup::PAGE_FIRST && this->lastCupOpen == 0) {
                    this->cursor = 6;
                }
                if (this->mode == clFlowCup::PAGE_SECOND && this->lastCupOpenSecond == 0) {
                    this->cursor = 6;
                }
            }
            if (this->cursor > 7) {
                this->cursor = 7;
                if (this->mode == clFlowCup::PAGE_FIRST &&
                    PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
                    this->switchBack->SetupAnim(0x18F, 1, 0);
                    this->switchTitle->SetupAnim(0x18E, 1, 0);
                    this->switchCaption->SetupAnim(0x1C7, 1, 0);
                    this->mode = clFlowCup::PAGE_SECOND;
                    this->cursor = 0;
                    this->state = clFlowCup::STATE_PAGE_TURN;
                    this->timer = 0;
                }
            }
            if (this->cursor < 0) {
                this->cursor = 0;
                if (this->mode == clFlowCup::PAGE_SECOND) {
                    this->switchBack->SetupAnim(0x185, 1, 0);
                    this->switchTitle->SetupAnim(0x184, 1, 0);
                    this->switchCaption->SetupAnim(0x1DD, 1, 0);
                    this->switchCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
                    this->mode = clFlowCup::PAGE_FIRST;
                    this->cursor = 7;
                    this->state = clFlowCup::STATE_PAGE_TURN;
                    this->timer = 0;
                }
            }
        }
        if (prev != this->cursor) {
            this->SetTileState(prev, TILE_UNSELECTED);
            this->SetTileState(this->cursor, TILE_SELECTED);
            PlayCupMusic(this->cursor);
            UpdateSides();
            PlaySelectChangeSE();
        }
        st = this->nextScene;
        switch (st) {
        case -1:
            CountDown(this);
            GetInputManager()->GetPlayer(0);
            if (teSingleton<clMenuInput>::GetInstance()->held == 1 || this->timeLeft < 0.0f) {
                SetRumbleMode(0, RUMBLE_FLASH, 1);
                MenuInput_Disable();
                if (this->cursor == 0) {
                    SetCourseParams(CUP_YI, 0, 0, 0);
                }
                if (this->cursor == 1) {
                    SetCourseParams(CUP_MR, 0, 0, 0);
                }
                if (this->cursor == 2) {
                    SetCourseParams(CUP_DN, 0, 0, 0);
                }
                if (this->cursor == 3) {
                    SetCourseParams(CUP_DK, 0, 0, 0);
                }
                if (this->cursor == 4) {
                    SetCourseParams(CUP_WC, 0, 0, 0);
                }
                if (this->cursor == 5) {
                    SetCourseParams(CUP_PC, 0, 0, 0);
                }
                if (this->cursor == 6) {
                    SetCourseParams(CUP_KP, 0, 0, 0);
                }
                if (this->cursor == 7) {
                    SetCourseParams(CUP_RB, 0, 0, 0);
                }
                StopTimer(this);
            }
            FlowTimer_Set(this->timeLeft);
            st = this->nextScene;
            break;
        }
        if (st != -1) {
            for (i = 0; i < 9; i++) {
                if (i == this->cursor) {
                    this->SetTileState(i, TILE_CHOSEN);
                } else {
                    this->SetTileState(i, TILE_DISMISS);
                }
            }
            delete this->pageBack;
            delete this->arrowLeft;
            delete this->arrowRight;
            this->pageBack = 0;
            this->timer = 0;
            this->arrowLeft = 0;
            this->arrowRight = 0;
            this->advance = 1;
            g_flowHintFade = -1;
            FlowCaption_Open(0x15, this->mode, 0);
        }
        break;
    }
    case clFlowCup::STATE_DECIDED:
        if (this->timer == 60) {
            this->SetTileState(this->cursor, TILE_LEAVE);
            FlowGuide_Close();
            if (this->music != 0 && this->musicState == 1) {
                this->musicState = 2;
                this->music->SetupAnim(0x35, 0, 0);
                this->music->SetAnimParam(RES_CUPSEL_BANNER_YOSHI, g_cupMusicIds[this->musicSel]);
                this->music->Preload();
            }
            this->showPageBack = 0;
            this->timer = 0;
            this->advance = 1;
            SetRumbleOutput(0, 0);
        }
        break;
    case clFlowCup::STATE_CLOSE:
        if (this->timer <= 10) {
            SetPairAlpha(1.0f - (float)this->timer / 10.0f);
            this->frameSlideX = -640.0f * ((float)this->timer / 10.0f);
        }
        if (this->timer >= 22 && this->music == 0) {
            return this->nextScene;
        }
        break;
    case clFlowCup::STATE_PAGE_TURN: {
        float base;
        const CupIcon *mark;

        if (this->mode == clFlowCup::PAGE_SECOND) {
            this->cupSlideX = -640.0f * ((float)this->timer / 20.0f);
        } else {
            this->cupSlideX = 640.0f * ((float)this->timer / 20.0f);
        }
        if (this->timer <= 10) {
            this->frameSlideX = -640.0f * ((float)this->timer / 10.0f);
        }
        if (this->timer >= 20) {
            this->cupSlideX = 0.0f;
            this->frameSlideX = 0.0f;
            this->state = clFlowCup::STATE_SELECT;
            this->timer = 0;
            if (this->mode == clFlowCup::PAGE_FIRST) {
                this->cursor = 7;
                this->pageBack->SetupAnim(0x185, 1, 0);
                this->pageTitle->SetupAnim(0x184, 1, 0);
                this->pageCaption->SetupAnim(0x1DD, 0, 0);
                this->pageCaption->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_CUP_SELECT);
                this->pageCaption->Preload();
            } else {
                this->cursor = 0;
                this->pageBack->SetupAnim(0x18F, 1, 0);
                this->pageTitle->SetupAnim(0x18E, 1, 0);
                this->pageCaption->SetupAnim(0x1C7, 1, 0);
            }
        }
        base = 640.0f + this->cupSlideX;
        if (this->mode == clFlowCup::PAGE_FIRST) {
            base = -640.0f + this->cupSlideX;
        }
        for (i = 0; i < 8; i++) {
            this->slots[i].sprite->SetX(this->cupSlideX + g_cupIconIds[i].x);
            this->icons[i]->SetX(base + g_cupIconIds[i].x);
        }
        {
            float x = 322.0f + base;

            this->switchBack->x = x;
            this->switchTitle->x = x;
        }
        if (this->timer >= 10) {
            this->switchCaption->x = 640.0f * ((float)(this->timer - 10) / 10.0f) + (-666.0f);
        } else {
            this->switchCaption->x = -666.0f;
        }
        break;
    }
    }
    if (this->pageCaption != 0) {
        this->pageCaption->x = -26.0f + this->frameSlideX;
        this->pageCaption->AdvanceAnim(0.0165f);
    }
    if (this->pageTitle != 0) {
        this->pageTitle->x = 320.0f + this->cupSlideX;
        this->pageTitle->AdvanceAnim(0.0165f);
    }
    if (this->pageBack != 0) {
        this->pageBack->SetPos(322.0f + this->cupSlideX, 225.0f);
        this->pageBack->AdvanceAnim(0.0165f);
    }
    for (i = 0; i < 9; i++) {
        this->TickSlot(i);
    }
    if (this->music != 0 && this->music->AdvanceAnim(0.0165f) == 0) {
        if (this->musicState == 0) {
            this->musicState++;
            PlayCupMusic(this->musicSel);
        }
        if (this->musicState == 2) {
            delete this->music;
            this->music = 0;
            this->musicState++;
        }
    }
    for (j = 0; j < 4; j++) {
        if (this->roundState[j] != -1) {
            ((&this->pairs[j].nextMark)[this->roundState[j]])->AdvanceAnim(0.0165f);
        }
    }
    if (this->message != 0) {
        this->message->AdvanceAnim(0.0165f);
    }
    if (this->arrowLeft != 0) {
        this->arrowLeft->AdvanceAnim(0.0165f);
    }
    if (this->arrowRight != 0) {
        this->arrowRight->AdvanceAnim(0.0165f);
    }
    return -1;
}

void clFlowCup::Draw() {
    int i;
    int j;
    int k;

    if (this->pageTitle != 0) {
        this->pageTitle->Draw();
    }
    if (this->pageBack != 0) {
        this->pageBack->Draw();
    }
    if (this->music != 0) {
        this->music->Draw();
    }
    if (this->pageCaption != 0) {
        this->pageCaption->Draw();
    }
    for (i = 0; i < 9; i++) {
        if (i != this->cursor && this->slots[i].sprite != 0) {
            if (this->slots[i].sprite != 0) {
                this->slots[i].sprite->Draw();
            }
        }
    }
    if (this->state != clFlowCup::STATE_PAGE_TURN && this->cursor % 2 == 1) {
        DrawSide();
    }
    if (this->slots[this->cursor].sprite != 0) {
        this->slots[this->cursor].sprite->Draw();
        if (this->mode == clFlowCup::PAGE_SECOND) {
            SpriteAnimSample info;

            this->slots[this->cursor].sprite->Sample((int)g_cupIconIds[this->cursor].sub, &info);
            SprSlot_Create(0x15F4, 5, 0, 0, 0);
            SprSlot_SetPos(info.x - 40.0f, 42.0f + info.y);
            SprSlot_SetScale(0.8f, 0.8f);
            SprSlot_SetColor(info.red, info.green, info.blue, info.alpha);
            SprSlot_Commit();
        }
    }
    if (this->state != clFlowCup::STATE_PAGE_TURN && this->cursor % 2 == 0) {
        DrawSide();
    }
    SprSlot_Create(g_cupNames[this->cursor].id0, 4, 0, 0, 0);
    SprSlot_SetPos(425.0f, 338.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, this->pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(g_cupNames[this->cursor].id1, 4, 0, 0, 0);
    if (isEnglishVersion() == 0) {
        SprSlot_SetPos(g_cupNames[this->cursor].xJp, 338.0f);
    } else {
        SprSlot_SetPos(g_cupNames[this->cursor].xEn, 338.0f);
    }
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, this->pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(0x174C, 4, 0, 0, 0);
    SprSlot_SetPos(274.0f, 386.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, this->pairAlpha);
    SprSlot_Commit();
    for (j = 0; j < 4; j++) {
        if (this->roundState[j] != -1) {
            ((&this->pairs[j].nextMark)[this->roundState[j]])->Draw();
        }
    }
    if (this->message != 0) {
        this->message->Draw();
    }
    if (this->state == clFlowCup::STATE_PAGE_TURN) {
        this->switchTitle->Draw();
        this->switchBack->Draw();
        this->switchCaption->Draw();
        for (k = 0; k < 9; k++) {
            this->icons[k]->Draw();
        }
    }
}

/* -inline deferred emits functions in reverse order of definition: these two come first in .text. */

/* Plain static helpers: each is generated on its own (in reverse source
 * order under -inline deferred), which is what puts their constants in the
 * target .sdata2 order, then inlined into its caller and stripped. */
static void StopTimer(clFlowCup *self) {
    self->nextScene = FLOW_ROUND;
    self->timeLeft = -1.0f;
    PlayDecideSE();
}

static void CountDown(clFlowCup *self) {
    self->timeLeft -= 0.016666668f;
}

/* Puts a cup tile's sprite on its animation, labels it and places it. The
 * last cup shows the next entry's label while it is still locked. */
inline void clFlowCup::ShowTile(CupSlot *slot, int index, int anim, float dy) {
    if (!slot->sprite) {
        slot->sprite = new Sprite(anim, 0, 0);
    } else {
        slot->sprite->SetupAnim(anim, 0, 0);
    }
    if (this->mode == clFlowCup::PAGE_FIRST && index == 7 && this->lastCupOpen == 0) {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[index + 1].label);
    } else if (this->mode == clFlowCup::PAGE_SECOND && index == 7 && this->lastCupOpenSecond == 0) {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[index + 1].label);
    } else {
        slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[index].label);
    }
    slot->sprite->SetAnimParam(RES_CUPSEL_NAME_YOSHI, g_cupIconIds[index].sub);
    slot->sprite->Preload();
    slot->sprite->SetPos(g_cupIconIds[index].x, dy + g_cupIconIds[index].y);
}

int clFlowCup::SetTileState(int index, int state) {
    CupSlot *slot = &this->slots[index];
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

#include "game/FigureSlotPrivate.h"

static inline float InterpolateFigurePosition(float start, float delta, int ticks) {
    return start + delta * (float)ticks / 12.0f;
}

unsigned char clFlowCup::TickSlot(int index) {
    CupSlot *slot = &this->slots[index];
    if (!slot->sprite) {
        return 0;
    }
    if (slot->sprite->AdvanceAnim(0.0165f) == 1) {
        return 1;
    }
    switch (slot->state) {
    case TILE_APPEAR:
        ShowTile(slot, index, 0x182, 0.0f);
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
                slot->sprite = new Sprite(0x181, 0, 0);
            } else {
                slot->sprite->SetupAnim(0x181, 0, 0);
            }
            if (this->mode == clFlowCup::PAGE_FIRST && index == 7 && !this->lastCupOpen) {
                slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[index + 1].label);
            } else if (this->mode == clFlowCup::PAGE_SECOND && index == 7 && !this->lastCupOpenSecond) {
                slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[index + 1].label);
            } else {
                slot->sprite->SetAnimParam(RES_CUPSEL_ICON_YOSHI, g_cupIconIds[index].label);
            }
            slot->sprite->SetAnimParam(RES_CUPSEL_NAME_YOSHI, g_cupIconIds[index].sub);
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
    FIGURE_LABEL_CUP_FIRST = 0x1EA2,
    FIGURE_LABEL_VARIANT_LAST = 0x1EB9
} FigureLabelId;
static inline FigureLabelId FigureLabel(clFlowCup *self) {
    int label = g_figureCupLabelIds[self->cursor];
    int page = self->mode == clFlowCup::PAGE_SECOND ? 8 : 0;
    return (FigureLabelId)(label + page);
}
void clFlowCup::RefreshUnlocks(int) {
    unsigned char first;
    int i;
    int offset;
    if (this->cursor == 0) {
        SetCourseParams(CUP_YI, 0, 0, 0);
    }
    if (this->cursor == 1) {
        SetCourseParams(CUP_MR, 0, 0, 0);
    }
    if (this->cursor == 2) {
        SetCourseParams(CUP_DN, 0, 0, 0);
    }
    if (this->cursor == 3) {
        SetCourseParams(CUP_DK, 0, 0, 0);
    }
    if (this->cursor == 4) {
        SetCourseParams(CUP_WC, 0, 0, 0);
    }
    if (this->cursor == 5) {
        SetCourseParams(CUP_PC, 0, 0, 0);
    }
    if (this->cursor == 6) {
        SetCourseParams(CUP_KP, 0, 0, 0);
    }
    if (this->cursor == 7) {
        SetCourseParams(CUP_RB, 0, 0, 0);
    }
    this->unlockedRounds = 0;
    first = 1;
    offset = this->mode == clFlowCup::PAGE_SECOND ? 4 : 0;
    for (i = 0; i < 4; i++) {
        if (RoundIsUnlocked(&g_playerData, i + offset)) {
            this->roundState[i] = 1;
            this->unlockedRounds++;
        } else if (first) {
            this->roundState[i] = 0;
            first = 0;
        } else {
            this->roundState[i] = -1;
        }
    }
    if (this->message) {
        if (RoundIsUnlocked(&g_playerData, this->mode == clFlowCup::PAGE_FIRST ? 3 : 7) == 1) {
            *this->labelParam = 0x175c;
            *this->valueParam = FigureLabel(this) + 8;
        } else {
            *this->labelParam = 0x175b;
            *this->valueParam = g_figureCupLabelIds[this->cursor];
        }
    }
}

/* Generated first (see StopTimer): their constants open the pool. */
static void CreateMusic(clFlowCup *self) {
    if (self->music == 0) {
        self->musicState = 0;
        self->musicSel = 0;
        self->music = new Sprite(0x36, 0, 0);
        self->music->SetAnimParam(RES_CUPSEL_BANNER_YOSHI, g_cupMusicIds[0]);
        self->music->Preload();
        self->music->SetPos(320.0f, 370.0f);
    }
}

static void TurnArrow(Sprite **arrow, float deg) {
    (*arrow)->rot = 0.017453292519943295 * deg;
    (*arrow)->SetScale(0.7f, 0.7f);
}
