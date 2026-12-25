/* ---- clFlowCup.cpp ---- */

/* Figure screen: the first label of each cup (+8 for the second page). */
extern "C" const short g_figureCupLabelIds[8] = {7842, 7843, 7844, 7845, 7846, 7847, 7848, 7849};

/* sdata symbols referenced from asm */
/* clFlowCup extab bundle: generated from target assembly. */
/*
 * clFlowCup::Draw    @ 0x801C7360 (0x3CC)
 * clFlowCup::Update  @ 0x801C772C (0x11C8)
 * clFlowCup::~clFlowCup @ 0x801C88F4 (0x1C0)
 * clFlowCup_Init   @ 0x801C8AB4 (0x7D4)
 *
 * Keep fragment order equal to target extab/extabindex and .text order.
 */
#include "game/GameIds.h"
#include "game/clFlow.h"
#include "game/MenuInput.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/InputState.h"

#include "game/types/Sprite.h"

#include "game/types/CupSide.h"
#include "game/types/PlayerData.h"

#include "game/types/clFlowProcess.h"

#include "game/types/clFlowCup.h"
#include "game/types/SpriteAnimSample.h"

struct CupName {
    short id0;
    short id1;
    float xEn;
    float xJp;
};

extern "C" {
extern CupName g_cupNames[];
#include "game/SpriteHandle.h"

/* === extracted from auto_clFlowCup_Draw_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
#include "game/BootDispatcher.h"

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

/* --- function index (1 fns, .text 0x801C7360..0x801C772C) ---
 * [  0] 0x801C7360 size:0x3CC   global Draw__9clFlowCupFv
 */

/* --- forward decls --- */
/* --- asm function bodies (.text order = fn address order) --- */
static inline void DrawSprite(void *spr) {
    if (spr != 0) {
        ((Sprite *)spr)->Draw();
    }
}

static inline void DrawSide(clFlowCup *self) {
    if (self->arrowLeft != 0 && self->showArrowLeft != 0) {
        self->arrowLeft->Draw();
    }
    if (self->arrowRight != 0 && self->showArrowRight != 0) {
        self->arrowRight->Draw();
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
#include "game/MenuInputEnable.h"
#include "game/PlayerData_AllCupsCleared3rd.h"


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

/* --- function index (1 fns, .text 0x801C772C..0x801C88F4) ---
 * [  0] 0x801C772C size:0x11C8  global Update__9clFlowCupFv
 */

/* --- forward decls --- */

static inline void SetPairAlpha(clFlowCup *self, float a) {
    self->pairs[0].a->alpha = a;
    self->pairs[0].b->alpha = a;
    self->pairs[1].a->alpha = a;
    self->pairs[1].b->alpha = a;
    self->pairs[2].a->alpha = a;
    self->pairs[2].b->alpha = a;
    self->pairs[3].a->alpha = a;
    self->pairs[3].b->alpha = a;
    self->message->alpha = a;
    self->pairAlpha = a;
}

static inline void PlayCupMusic(clFlowCup *self, int sel) {
    if (self->music != 0 && self->musicState == 1) {
        self->musicSel = sel;
        self->music->SetupAnim(0x183, 0, 0);
        Sprite_SetAnimParam(self->music, 0x1744, g_cupMusicIds[self->musicSel]);
        self->music->Preload();
        self->music->SetFlag(1);
    }
}

static inline void SetX(Sprite *spr, float x) {
    spr->x = x;
}

#include "game/SpritePosInline.h"



/* === extracted from auto_clFlowCup_Dtor_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

/* --- function index (1 fns, .text 0x801C88F4..0x801C8AB4) ---
 * [  0] 0x801C88F4 size:0x1C0   global __dt__9clFlowCupFv
 */

/* --- forward decls --- */

static void TurnArrow(Sprite **arrow, float deg);
static void CreateMusic(clFlowCup *self);
static void CountDown(clFlowCup *self);
static void StopTimer(clFlowCup *self);

static inline void UpdateSides(clFlowCup *self) {
    Sprite *spr;

    self->RefreshUnlocks(self->round);
    self->showArrowLeft = 0;
    spr = self->arrowLeft;
    if (spr != 0) {
        Sprite_SetPos(spr, g_cupArrowPositions[self->round].x0, g_cupArrowPositions[self->round].y0);
        TurnArrow(&self->arrowLeft, g_cupArrowPositions[self->round].rot0);
        if (self->round != 0 || self->mode == clFlowCup::PAGE_SECOND) {
            self->showArrowLeft = 1;
        }
    }
    self->showArrowRight = 0;
    spr = self->arrowRight;
    if (spr != 0) {
        { float x = g_cupArrowPositions[self->round].x1; Sprite_SetPos(spr, x, g_cupArrowPositions[self->round].y1); }
        TurnArrow(&self->arrowRight, g_cupArrowPositions[self->round].rot1);
        if (self->round != 7) {
            self->showArrowRight = 1;
        }
        if (self->mode == clFlowCup::PAGE_FIRST && PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
            self->showArrowRight = 1;
        }
        if (self->mode == clFlowCup::PAGE_FIRST && self->round == 6 && self->lastCupOpen == 0) {
            self->showArrowRight = 0;
        }
        if (self->mode == clFlowCup::PAGE_SECOND && self->round == 6 && self->lastCupOpenSecond == 0) {
            self->showArrowRight = 0;
        }
    }
}

static inline int GetRound(clFlowCup *self) {
    int round = 0;
    if (self->mode == clFlowCup::PAGE_SECOND) {
        round = 4;
    }
    return round;
}

/* === clFlowCup_Init (C++ ctor) === */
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
    PreloadResource(0x1736);
    PreloadResource(0x1AE3);
    PreloadResource(0x1777);
    PreloadResource(0x178B);
    PreloadResource(0x194C);
    PreloadResource(0x195E);
    PreloadResource(0x196F);
    PreloadResource(0x197C);
    PreloadResource(0x1780);
    PreloadResource(0x1794);
    PreloadResource(0x1744);
    PreloadResource(0x175E);
    PreloadResource(0x1EA2);
    PreloadResource(0x1EAA);
    PreloadResource(0x1EB2);
    PreloadResource(0x1EBA);
    PreloadResource(0x1863);
    PreloadResource(0x18BA);
    for (i = 0; i < 9; i++) {
        slots[i].state = TILE_NONE;
        slots[i].phase = 0;
        slots[i].ticks = 0;
        slots[i].sprite = 0;
    }
    round = 0;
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
    mode = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass);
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
    if (!IsCardValid()) {
        lastCupOpen = lastCupOpenSecond = 1;
    }
    pairs[0].a = new Sprite(0x186, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].a = new Sprite(0x187, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].a = new Sprite(0x188, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].a = new Sprite(0x189, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[0].b = new Sprite(0x18A, 1, 116.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].b = new Sprite(0x18B, 1, 225.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].b = new Sprite(0x18C, 1, 335.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].b = new Sprite(0x18D, 1, 440.0f, 392.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        roundState[i] = -1;
    }
    message = new Sprite(0x1DE, 1, 553.0f, 370.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    labelParam = message->FindParam(0x175B);
    valueParam = message->FindParam(0x1EA3);
    this->RefreshUnlocks(round);
    for (int k = 0; k < 9; k++) {
        icons[k] = new Sprite(0x180, 1, 0);
        Sprite_SetAnimParam(icons[k], 0x1777, g_cupIconIds[k].label);
        Sprite_SetPos(icons[k], 640.0f + g_cupIconIds[k].x, g_cupIconIds[k].y);
        icons[k]->SetScale(0.7f);
    }
    switchBack = new Sprite(0x18F, 1, 962.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchTitle = new Sprite(0x18E, 1, 960.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    switchCaption = new Sprite(0x1C7, 0, (-666.0f), 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    if (mode == clFlowCup::PAGE_SECOND) {
        pageTitle = new Sprite(0x3A, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(0x1C7, 0, (-26.0f), 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        pageTitle = new Sprite(0x38, 0, 320.0f, 191.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        pageCaption = new Sprite(0xC8, 0, (-26.0f), 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        Sprite_SetAnimParam(pageCaption, 0x1AD4, 0x1AE3);
    }
    if (MenuInput_Get() != 0) {
        MenuInput_SetEnabled(1);
    }
    InitBGM();
    FlowTimer_Set((-1.0f));
    SetupBgSprites(1);
    CreateMusic(this);
    InitRumbleController(1);
}

#define self this
clFlowCup::~clFlowCup() {
    int round;
    int i;
    int j;

    DestroyRumbleController();
    g_roundIndex = GetRound(self);
    if (MenuInput_Get() != 0) {
        MenuInput_SetEnabled(0);
    }
    FlowTimer_Set((-1.0f));
    ReleaseResource(g_cupNames[0].id1);
    ReleaseResource(g_cupNames[0].id0);
    Sprite_Destroy(self->arrowLeft, 1);
    Sprite_Destroy(self->arrowRight, 1);
    Sprite_Destroy(self->pageBack, 1);
    Sprite_Destroy(self->pageTitle, 1);
    Sprite_Destroy(self->pageCaption, 1);
    Sprite_Destroy(self->message, 1);
    Sprite_Destroy(self->music, 1);
    Sprite_Destroy(self->switchBack, 1);
    Sprite_Destroy(self->switchTitle, 1);
    Sprite_Destroy(self->switchCaption, 1);
    for (i = 0; i < 9; i++) {
        Sprite_Destroy(self->slots[i].sprite, 1);
        Sprite_Destroy(self->icons[i], 1);
    }
    for (j = 0; j < 4; j++) {
        Sprite_Destroy(self->pairs[j].a, 1);
        Sprite_Destroy(self->pairs[j].b, 1);
    }
    SpriteSystem_ReleaseResources();
}
#undef self

#define self this
int clFlowCup::Update() {
    int i;
    int j;

    RumbleUpdate();
    if (self->advance != 0) {
        self->state++;
        self->advance = 0;
    }
    self->timer++;
    switch (self->state) {
    case clFlowCup::STATE_OPEN:
        if (self->timer == 1) {
            self->SetTileState(0, TILE_APPEAR);
        }
        if (self->timer == 6) {
            self->SetTileState(1, TILE_APPEAR);
        }
        if (self->timer == 10) {
            self->SetTileState(2, TILE_APPEAR);
        }
        if (self->timer == 14) {
            self->SetTileState(3, TILE_APPEAR);
        }
        if (self->timer == 18) {
            self->SetTileState(4, TILE_APPEAR);
        }
        if (self->timer == 20) {
            self->SetTileState(5, TILE_APPEAR);
        }
        if (self->timer == 22) {
            self->SetTileState(6, TILE_APPEAR);
        }
        if (self->timer == 26) {
            self->SetTileState(7, TILE_APPEAR);
        }
        if (self->timer == 30) {
            if (self->mode == clFlowCup::PAGE_SECOND) {
                self->pageTitle->SetupAnim(0x18E, 1, 0);
                self->pageCaption->SetupAnim(0x1C7, 1, 0);
            } else {
                self->pageTitle->SetupAnim(0x184, 1, 0);
                self->pageCaption->SetupAnim(0x1DD, 1, 0);
                Sprite_SetAnimParam(self->pageCaption, 0x1AD4, 0x1AE3);
            }
        }
        if (self->timer == 40) {
            if (self->mode == clFlowCup::PAGE_SECOND) {
                self->pageBack = new Sprite(0x18F, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            } else {
                self->pageBack = new Sprite(0x185, 1, 322.0f, 225.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            }
            self->showPageBack = 1;
        }
        if (self->timer == 60) {
            self->arrowLeft = new Sprite(0x9C, 1, 0);
            self->arrowRight = new Sprite(0x9C, 1, 0);
            self->arrowLeft->SetFlag(1);
            self->arrowRight->SetFlag(1);
            self->SetTileState(self->round, TILE_SELECTED);
            UpdateSides(self);
            FlowTimer_Set(self->timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            self->advance = 1;
            SetRumbleOutput(0, 1);
        }
        if (self->timer >= 18 && self->timer <= 30) {
            SetPairAlpha(self, ((float)self->timer - 18.0f) / 12.0f);
        }
        break;
    case clFlowCup::STATE_SELECT: {
        int prev = self->round;
        int st;

        if (MenuInput_Get() != 0) {
            { InputState *st = MenuInput_Get(); self->round += st->dir; }
            if (self->round > 6) {
                if (self->mode == clFlowCup::PAGE_FIRST && self->lastCupOpen == 0) {
                    self->round = 6;
                }
                if (self->mode == clFlowCup::PAGE_SECOND && self->lastCupOpenSecond == 0) {
                    self->round = 6;
                }
            }
            if (self->round > 7) {
                self->round = 7;
                if (self->mode == clFlowCup::PAGE_FIRST && PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
                    self->switchBack->SetupAnim(0x18F, 1, 0);
                    self->switchTitle->SetupAnim(0x18E, 1, 0);
                    self->switchCaption->SetupAnim(0x1C7, 1, 0);
                    self->mode = clFlowCup::PAGE_SECOND;
                    self->round = 0;
                    self->state = clFlowCup::STATE_PAGE_TURN;
                    self->timer = 0;
                }
            }
            if (self->round < 0) {
                self->round = 0;
                if (self->mode == clFlowCup::PAGE_SECOND) {
                    self->switchBack->SetupAnim(0x185, 1, 0);
                    self->switchTitle->SetupAnim(0x184, 1, 0);
                    self->switchCaption->SetupAnim(0x1DD, 1, 0);
                    Sprite_SetAnimParam(self->switchCaption, 0x1AD4, 0x1AE3);
                    self->mode = clFlowCup::PAGE_FIRST;
                    self->round = 7;
                    self->state = clFlowCup::STATE_PAGE_TURN;
                    self->timer = 0;
                }
            }
        }
        if (prev != self->round) {
            self->SetTileState(prev, TILE_UNSELECTED);
            self->SetTileState(self->round, TILE_SELECTED);
            PlayCupMusic(self, self->round);
            UpdateSides(self);
            PlaySelectChangeSE();
        }
        st = self->nextScene;
        switch (st) {
        case -1:
            CountDown(self);
            InputMgr_GetPlayer(GetInputManager(), 0);
            if (MenuInput_Get()->held == 1 || self->timeLeft < 0.0f) {
                SetRumbleMode(0, 1, 1);
                if (MenuInput_Get() != 0) {
                    MenuInput_SetEnabled(0);
                }
                if (self->round == 0) {
                    SetCourseParams(7, 0, 0, 0);
                }
                if (self->round == 1) {
                    SetCourseParams(1, 0, 0, 0);
                }
                if (self->round == 2) {
                    SetCourseParams(8, 0, 0, 0);
                }
                if (self->round == 3) {
                    SetCourseParams(2, 0, 0, 0);
                }
                if (self->round == 4) {
                    SetCourseParams(3, 0, 0, 0);
                }
                if (self->round == 5) {
                    SetCourseParams(4, 0, 0, 0);
                }
                if (self->round == 6) {
                    SetCourseParams(5, 0, 0, 0);
                }
                if (self->round == 7) {
                    SetCourseParams(6, 0, 0, 0);
                }
                StopTimer(self);
            }
            FlowTimer_Set(self->timeLeft);
            st = self->nextScene;
            break;
        }
        if (st != -1) {
            for (i = 0; i < 9; i++) {
                if (i == self->round) {
                    self->SetTileState(i, TILE_CHOSEN);
                } else {
                    self->SetTileState(i, TILE_DISMISS);
                }
            }
            Sprite_Destroy(self->pageBack, 1);
            Sprite_Destroy(self->arrowLeft, 1);
            Sprite_Destroy(self->arrowRight, 1);
            self->pageBack = 0;
            self->timer = 0;
            self->arrowLeft = 0;
            self->arrowRight = 0;
            self->advance = 1;
            g_flowHintFade = -1;
            FlowCaption_Open(0x15, self->mode, 0);
        }
        break;
    }
    case clFlowCup::STATE_DECIDED:
        if (self->timer == 60) {
            self->SetTileState(self->round, TILE_LEAVE);
            FlowGuide_Close();
            if (self->music != 0 && self->musicState == 1) {
                self->musicState = 2;
                self->music->SetupAnim(0x35, 0, 0);
                Sprite_SetAnimParam(self->music, 0x1744, g_cupMusicIds[self->musicSel]);
                self->music->Preload();
            }
            self->showPageBack = 0;
            self->timer = 0;
            self->advance = 1;
            SetRumbleOutput(0, 0);
        }
        break;
    case clFlowCup::STATE_CLOSE:
        if (self->timer <= 10) {
            SetPairAlpha(self, 1.0f - (float)self->timer / 10.0f);
            self->frameSlideX = (-640.0f) * ((float)self->timer / 10.0f);
        }
        if (self->timer >= 22 && self->music == 0) {
            return self->nextScene;
        }
        break;
    case clFlowCup::STATE_PAGE_TURN: {
        float base;
        const CupIcon *mark;

        if (self->mode == clFlowCup::PAGE_SECOND) {
            self->cupSlideX = (-640.0f) * ((float)self->timer / 20.0f);
        } else {
            self->cupSlideX = 640.0f * ((float)self->timer / 20.0f);
        }
        if (self->timer <= 10) {
            self->frameSlideX = (-640.0f) * ((float)self->timer / 10.0f);
        }
        if (self->timer >= 20) {
            self->cupSlideX = 0.0f;
            self->frameSlideX = 0.0f;
            self->state = clFlowCup::STATE_SELECT;
            self->timer = 0;
            if (self->mode == clFlowCup::PAGE_FIRST) {
                self->round = 7;
                self->pageBack->SetupAnim(0x185, 1, 0);
                self->pageTitle->SetupAnim(0x184, 1, 0);
                self->pageCaption->SetupAnim(0x1DD, 0, 0);
                Sprite_SetAnimParam(self->pageCaption, 0x1AD4, 0x1AE3);
                self->pageCaption->Preload();
            } else {
                self->round = 0;
                self->pageBack->SetupAnim(0x18F, 1, 0);
                self->pageTitle->SetupAnim(0x18E, 1, 0);
                self->pageCaption->SetupAnim(0x1C7, 1, 0);
            }
        }
        base = 640.0f + self->cupSlideX;
        if (self->mode == clFlowCup::PAGE_FIRST) {
            base = (-640.0f) + self->cupSlideX;
        }
        for (i = 0; i < 8; i++) {
            SetX(self->slots[i].sprite, self->cupSlideX + g_cupIconIds[i].x);
            SetX(self->icons[i], base + g_cupIconIds[i].x);
        }
        {
            float x = 322.0f + base;

            self->switchBack->x = x;
            self->switchTitle->x = x;
        }
        if (self->timer >= 10) {
            self->switchCaption->x = 640.0f * ((float)(self->timer - 10) / 10.0f) + (-666.0f);
        } else {
            self->switchCaption->x = (-666.0f);
        }
        break;
    }
    }
    if (self->pageCaption != 0) {
        self->pageCaption->x = (-26.0f) + self->frameSlideX;
        self->pageCaption->AdvanceAnim(0.0165f);
    }
    if (self->pageTitle != 0) {
        self->pageTitle->x = 320.0f + self->cupSlideX;
        self->pageTitle->AdvanceAnim(0.0165f);
    }
    if (self->pageBack != 0) {
        Sprite_SetPos(self->pageBack, 322.0f + self->cupSlideX, 225.0f);
        self->pageBack->AdvanceAnim(0.0165f);
    }
    for (i = 0; i < 9; i++) {
        self->TickSlot(i);
    }
    if (self->music != 0 && self->music->AdvanceAnim(0.0165f) == 0) {
        if (self->musicState == 0) {
            self->musicState++;
            PlayCupMusic(self, self->musicSel);
        }
        if (self->musicState == 2) {
            Sprite_Destroy(self->music, 1);
            self->music = 0;
            self->musicState++;
        }
    }
    for (j = 0; j < 4; j++) {
        if (self->roundState[j] != -1) {
            ((&self->pairs[j].a)[self->roundState[j]])->AdvanceAnim(0.0165f);
        }
    }
    if (self->message != 0) {
        self->message->AdvanceAnim(0.0165f);
    }
    if (self->arrowLeft != 0) {
        self->arrowLeft->AdvanceAnim(0.0165f);
    }
    if (self->arrowRight != 0) {
        self->arrowRight->AdvanceAnim(0.0165f);
    }
    return -1;
}
#undef self

#define self this
void clFlowCup::Draw() {
    int i;
    int j;
    int k;

    if (self->pageTitle != 0) {
        self->pageTitle->Draw();
    }
    if (self->pageBack != 0) {
        self->pageBack->Draw();
    }
    if (self->music != 0) {
        self->music->Draw();
    }
    if (self->pageCaption != 0) {
        self->pageCaption->Draw();
    }
    for (i = 0; i < 9; i++) {
        if (i != self->round && self->slots[i].sprite != 0) {
            DrawSprite(self->slots[i].sprite);
        }
    }
    if (self->state != clFlowCup::STATE_PAGE_TURN && self->round % 2 == 1) {
        DrawSide(self);
    }
    if (self->slots[self->round].sprite != 0) {
        self->slots[self->round].sprite->Draw();
        if (self->mode == clFlowCup::PAGE_SECOND) {
            SpriteAnimSample info;

            self->slots[self->round].sprite->Sample((int)g_cupIconIds[self->round].sub, &info);
            SprSlot_Create(0x15F4, 5, 0, 0, 0);
            SprSlot_SetPos(info.x - 40.0f, 42.0f + info.y);
            SprSlot_SetScale(0.8f, 0.8f);
            SprSlot_SetColor(info.red, info.green, info.blue, info.alpha);
            SprSlot_Commit();
        }
    }
    if (self->state != clFlowCup::STATE_PAGE_TURN && self->round % 2 == 0) {
        DrawSide(self);
    }
    SprSlot_Create(g_cupNames[self->round].id0, 4, 0, 0, 0);
    SprSlot_SetPos(425.0f, 338.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, self->pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(g_cupNames[self->round].id1, 4, 0, 0, 0);
    if (isJapanese() == 0) {
        SprSlot_SetPos(g_cupNames[self->round].xEn, 338.0f);
    } else {
        SprSlot_SetPos(g_cupNames[self->round].xJp, 338.0f);
    }
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, self->pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(0x174C, 4, 0, 0, 0);
    SprSlot_SetPos(274.0f, 386.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, self->pairAlpha);
    SprSlot_Commit();
    for (j = 0; j < 4; j++) {
        if (self->roundState[j] != -1) {
            ((&self->pairs[j].a)[self->roundState[j]])->Draw();
        }
    }
    if (self->message != 0) {
        self->message->Draw();
    }
    if (self->state == clFlowCup::STATE_PAGE_TURN) {
        self->switchTitle->Draw();
        self->switchBack->Draw();
        self->switchCaption->Draw();
        for (k = 0; k < 9; k++) {
            self->icons[k]->Draw();
        }
    }
}
#undef self

/* -inline deferred emits functions in reverse order of definition: these two come first in .text. */
#include "game/sprite/Sprite.h"
#include "game/types/Sprite.h"
extern "C" {
#include "game/clGame.h"
}

/* Plain static helpers: each is generated on its own (in reverse source
 * order under -inline deferred), which is what puts their constants in the
 * target .sdata2 order, then inlined into its caller and stripped. */
static void StopTimer(clFlowCup *self) {
    self->nextScene = FLOW_ROUND;
    self->timeLeft = (-1.0f);
    PlayDecideSE();
}

static void CountDown(clFlowCup *self) {
    self->timeLeft -= 0.016666668f;
}

/* Puts a cup tile's sprite on its animation, labels it and places it. The
 * last cup shows the next entry's label while it is still locked. */
static inline void ShowTile(clFlowCup *self, CupSlot *slot, int index, int anim, float dy)
{
    if (!slot->sprite) slot->sprite = new Sprite(anim, 0, 0);
    else slot->sprite->SetupAnim(anim, 0, 0);
    if (self->mode == clFlowCup::PAGE_FIRST && index == 7 && self->lastCupOpen == 0)
        Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
    else if (self->mode == clFlowCup::PAGE_SECOND && index == 7 && self->lastCupOpenSecond == 0)
        Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
    else Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index].label);
    Sprite_SetAnimParam(slot->sprite, 0x1780, g_cupIconIds[index].sub);
    slot->sprite->Preload();
    slot->sprite->SetPos(g_cupIconIds[index].x, dy + g_cupIconIds[index].y);
}

int clFlowCup::SetTileState(int index, int state) {
    CupSlot *slot = &this->slots[index];
    if (state == TILE_APPEAR) { if (slot->state != TILE_NONE) return 0; }
    else { if (slot->state == TILE_NONE) return 0; }
    slot->state = state;
    slot->phase = 0;
    slot->ticks = 0;
    switch (state) {
    case TILE_APPEAR:
        ShowTile(this, slot, index, 52, 0.0f);
        slot->sprite->SetScale(0.7f);
        break;
    case TILE_UNSELECTED:
        ShowTile(this, slot, index, 384, 0.0f);
        slot->sprite->SetScale(0.7f);
        slot->sprite->SetFlag(1);
        break;
    case TILE_DISMISS:
        ShowTile(this, slot, index, 49, 0.0f);
        slot->sprite->SetScale(0.7f);
        break;
    case TILE_SELECTED:
        ShowTile(this, slot, index, 50, 15.0f);
        slot->sprite->SetScale(1.0f);
        slot->sprite->SetFlag(1);
        break;
    case TILE_CHOSEN:
        ShowTile(this, slot, index, 51, 15.0f);
        slot->sprite->SetScale(1.0f);
        break;
    case TILE_LEAVE: slot->sprite->SetFlag(0); break;
    }
    return 1;
}

#include "game/FigureSlotPrivate.h"

static inline float InterpolateFigurePosition(float start, float delta, int ticks) {
    return start + delta * (float)ticks / 12.0f;
}

unsigned char clFlowCup::TickSlot(int index) {
    CupSlot* slot=&this->slots[index];
    if(!slot->sprite) return 0;
    if(slot->sprite->AdvanceAnim(0.0165f) == 1) return 1;
    switch(slot->state) {
    case TILE_APPEAR:
        ShowTile(this, slot, index, 0x182, 0.0f);
        slot->sprite->SetScale(0.7f);
        slot->sprite->SetFlag(1);
        break;
    case TILE_DISMISS:
        Sprite_Destroy(slot->sprite,1); slot->state=TILE_NONE; slot->sprite=0; return 0;
    case TILE_CHOSEN:
        if(slot->phase == 0) {
            if(!slot->sprite) slot->sprite=new Sprite(0x181,0,0);
            else slot->sprite->SetupAnim(0x181,0,0);
            if(this->mode == clFlowCup::PAGE_FIRST && index == 7 && !this->lastCupOpen)
                Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index+1].label);
            else if(this->mode == clFlowCup::PAGE_SECOND && index == 7 && !this->lastCupOpenSecond)
                Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index+1].label);
            else Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index].label);
            Sprite_SetAnimParam(slot->sprite,0x1780,g_cupIconIds[index].sub);
            slot->sprite->Preload();
            slot->sprite->SetPos(g_cupIconIds[index].x,15.0f+g_cupIconIds[index].y);
            slot->sprite->SetScale(1.0f);
            slot->phase++;
        } else if(slot->phase == 1) {
            float dx=320.0f-g_cupIconIds[index].x;
            float dy=260.0f-g_cupIconIds[index].y;
            slot->ticks++;
            float x=InterpolateFigurePosition(g_cupIconIds[index].x,dx,slot->ticks);
            float y=InterpolateFigurePosition(g_cupIconIds[index].y,dy,slot->ticks);
            slot->sprite->SetPos(x,y);
            if(slot->ticks>=12) slot->phase++;
        }
        break;
    case TILE_LEAVE:
        slot->ticks++;
        slot->sprite->SetPos(320.0f-640.0f*(float)slot->ticks/12.0f,260.0f);
        if(slot->ticks>=12) { Sprite_Destroy(slot->sprite,1); slot->state=TILE_NONE; slot->sprite=0; }
        return 0;
    case TILE_UNSELECTED: case TILE_SELECTED: default: break;
    }
    return 1;
}

/* ---- clFlowFigure_Unlocks.c ---- */
#include "game/types/PlayerData.h"
/* Figure flow round availability, 801C64DC: which rounds of the cup page are
 * open. Under -inline deferred it is generated last, so it comes first in
 * .text. */
/* Cup labels and their page/completion variants form blocks of eight IDs. */
typedef enum {
    FIGURE_LABEL_CUP_FIRST = 0x1EA2,
    FIGURE_LABEL_VARIANT_LAST = 0x1EB9
} FigureLabelId;
static inline FigureLabelId FigureLabel(clFlowCup *self) {
    int label = g_figureCupLabelIds[self->round];
    int page = self->mode == clFlowCup::PAGE_SECOND ? 8 : 0;
    return (FigureLabelId)(label + page);
}
void clFlowCup::RefreshUnlocks(int) {
    unsigned char first;
    int i;
    int offset;
    if(this->round == 0) SetCourseParams(7,0,0,0);
    if(this->round == 1) SetCourseParams(1,0,0,0);
    if(this->round == 2) SetCourseParams(8,0,0,0);
    if(this->round == 3) SetCourseParams(2,0,0,0);
    if(this->round == 4) SetCourseParams(3,0,0,0);
    if(this->round == 5) SetCourseParams(4,0,0,0);
    if(this->round == 6) SetCourseParams(5,0,0,0);
    if(this->round == 7) SetCourseParams(6,0,0,0);
    this->unlockedRounds=0;
    first=1;
    offset=this->mode == clFlowCup::PAGE_SECOND ? 4 : 0;
    for(i=0;i<4;i++) {
        if(RoundIsUnlocked(&g_playerData,i+offset)) {
            this->roundState[i]=1; this->unlockedRounds++;
        } else if(first) { this->roundState[i]=0; first=0; }
        else this->roundState[i]=-1;
    }
    if(this->message) {
        if(RoundIsUnlocked(&g_playerData,this->mode == clFlowCup::PAGE_FIRST ? 3 : 7) == 1) {
            *this->labelParam=0x175c;
            *this->valueParam=FigureLabel(this)+8;
        } else {
            *this->labelParam=0x175b;
            *this->valueParam=g_figureCupLabelIds[this->round];
        }
    }
}

/* Generated first (see StopTimer): their constants open the pool. */
static void CreateMusic(clFlowCup *self) {
    if (self->music == 0) {
        self->musicState = 0;
        self->musicSel = 0;
        self->music = new Sprite(0x36, 0, 0);
        Sprite_SetAnimParam(self->music, 0x1744, g_cupMusicIds[0]);
        self->music->Preload();
        Sprite_SetPos(self->music, 320.0f, 370.0f);
    }
}

static void TurnArrow(Sprite **arrow, float deg) {
    (*arrow)->rot = 0.017453292519943295 * deg;
    (*arrow)->SetScale(0.7f, 0.7f);
}
