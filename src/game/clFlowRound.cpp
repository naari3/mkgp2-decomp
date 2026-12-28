/* clFlowRound (0x801C9288..0x801CB620): the round (race 1-4) select flow of
 * a cup. A polymorphic class with RTTI: the ctor stores the vtable between
 * the clFlowProcess base ctor and the ResCtrl member ctors, and -inline
 * deferred makes CW pool the compiler-generated vtable with the TU's .data.
 */
#include "game/clFlow.h"
#include "game/GameIds.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/bitfields.h"
#include "game/types/PlayerData.h"

#include "game/types/size_t.h"
#include "game/types/clMenuInput.h"

#include "game/types/ResCtrl.h"

#include "game/types/Sprite.h"

struct SprFlag {
    Sprite *spr;
    unsigned char visible;
    unsigned char fadingOut; /* 0 fading in, 1 fading out (over 8 frames) */
    int fadeFrame;
    inline SprFlag();
    void ShowFlag();
    void Hide();
};

#include "game/types/clFlowRound.h"

#include "game/types/operator_new.h"

extern "C" {
#include "game/Debug.h"
#include "game/SpriteHandle.h"
#include "game/PlayerDataCard.h"
#include "game/clGame.h"
#include "game/CourseUiTables.h"
#include "game/types/operator_new.h"
#include "game/types/clMenuInput.h"

/* === .data 0x8049AE70..0x8049AFD0 === */
struct RoundPos {
    short id0;
    short id1;
    float x;
    float y;
};

RoundPos g_roundTilePos[4] = { { 6481, 6476, 84.0f, 200.0f }, { 6482, 6477, 208.0f, 260.0f }, { 6483, 6478, 323.0f, 200.0f }, { 6484, 6479, 456.0f, 260.0f } };
struct RoundResPair {
    short a;
    short b;
};

static RoundResPair s_roundRes[8][4] = {
    { { 6758, 6624 }, { 6759, 6625 }, { 6758, 6624 }, { 6759, 6625 } },
    { { 6686, 6576 }, { 6687, 6577 }, { 6686, 6576 }, { 6687, 6577 } },
    { { 6741, 6612 }, { 6740, 6613 }, { 6741, 6612 }, { 6740, 6613 } },
    { { 6650, 6552 }, { 6651, 6553 }, { 6650, 6552 }, { 6651, 6553 } },
    { { 6632, 6540 }, { 6633, 6541 }, { 6632, 6540 }, { 6633, 6541 } },
    { { 6704, 6588 }, { 6705, 6589 }, { 6704, 6588 }, { 6705, 6589 } },
    { { 6668, 6564 }, { 6669, 6565 }, { 6668, 6564 }, { 6669, 6565 } },
    { { 6722, 6600 }, { 6723, 6601 }, { 6722, 6600 }, { 6723, 6601 } }
};
static int s_roundB0[4] = { 0, 0, 0, 0 };
static int s_roundAnim[18] = {
    401, 446, 442, 60, 128, 60, 62, 130, 62, 61, 129, 61, 59, 127, 114, 400, 445, 441
};
static short s_roundTitle[10] = { 6511, 6512, 6513, 6514, 6515, 6516, 6517, 6518, 0, 0 };
short g_cupRoundResRow[10] = {
    -1, 1, 3, 4, 5, 6, 7, 0,
    2, 0
};
short g_cupBannerRes[8] = {
    5869, 5870, 5871, 5872, 5893, 5894, 5895, 5896
};

/* === .sdata 0x806CFDF0 (RTTI objects follow) === */
short g_roundMirrorLabels[4] = { 0x1977, 0x1978, 0x1979, 0x197A };

/* === .rodata 0x8039B308..0x8039B3C8 (class names and the debug string follow) === */
extern const short kCupPanelResIds[8][3];
struct RoundArrow {
    float lx;
    float ly;
    float lrot;
    float rx;
    float ry;
    float rrot;
};
extern const RoundArrow kRoundArrows[4];
/* Cup panel resource per cup, by how far the cup is cleared (locked, unlocked, completed). */
const short kCupPanelResIds[8][3] = {
    { 0x1A24, 0x1A25, 0x1A26 }, /* CUP_MR */
    { 0x1A00, 0x1A01, 0x1A02 }, /* CUP_DK */
    { 0x19EE, 0x19EF, 0x19F0 }, /* CUP_WC */
    { 0x1A36, 0x1A37, 0x1A38 }, /* CUP_PC */
    { 0x1A12, 0x1A13, 0x1A14 }, /* CUP_KP */
    { 0x1A48, 0x1A49, 0x1A4A }, /* CUP_RB */
    { 0x1A6C, 0x1A6D, 0x1A6E }, /* CUP_YI */
    { 0x1A5A, 0x1A5B, 0x1A5C } /* CUP_DN */
};
/* Left and right arrow position and angle around each round tile. */
const RoundArrow kRoundArrows[4] = {
    { 0.0f, 0.0f, 0.0f, 144.0f, 204.0f, -40.0f }, { 124.0f, 195.0f, 150.0f, 260.0f, 195.0f, 40.0f },
    { 254.0f, 204.0f, -150.0f, 388.0f, 204.0f, -40.0f }, { 384.0f, 195.0f, 150.0f, 0.0f, 0.0f, 0.0f },
};
}

extern "C" {
static inline void DrawSprite(Sprite *spr) {
    if (spr != 0) {
        spr->Draw();
    }
}

}
#include "game/types/CupCourseEntry.h"
#include "game/ItemSelectAllowed.h"
extern "C" {
struct InputManager;
#include "game/InputMgr.h"
}


/* ASSUMED function boundaries. The file is written from the constructor down
 * and -inline deferred compiles it from the bottom up, which gives the .text
 * order (SetTileState, Draw, Update, destructor, constructor). The
 * float pool shows what else was compiled on the way: the literals of
 * PlaceArrows, CreateTitle and UpdateTile come before those of
 * SetTileState, and those of CheckDecide between it and Draw. So these
 * were ordinary functions (not `inline`): each was compiled where it stands,
 * expanded into its only callers by automatic inlining, and its own copy was
 * dropped by the linker. CreateTile has no literal of its own; it is the body
 * SetTileState and UpdateTile share. The names are ours. */
static void PlaceArrows(clFlowRound *self);
static void CreateTitle(clFlowRound *self);
static int CheckDecide(clFlowRound *self);
static void UpdateTile(clFlowRound *self, int j);
static void CreateTile(clFlowRound *self, int j, int base, float dy, float scale);

inline void clFlowRound::SetTitle(int idx) {
    if (this->title != 0 && this->titleState == 1) {
        this->titleIndex = idx;
        this->title->SetupAnim(0x1BF, 0, 0);
        this->title->SetAnimParam(0x1970, s_roundTitle[g_cupRoundResRow[g_cupId]]);
        this->title->Preload();
        this->title->SetLoop(1);
    }
}

inline void SprFlag::ShowFlag() {
    if (visible != 1 || fadingOut != 0) {
        visible = 1;
        fadingOut = 0;
        fadeFrame = 0;
    }
}

inline void SprFlag::Hide() {
    if (visible != 0 && fadingOut != 1) {
        fadingOut = 1;
        fadeFrame = 0;
    }
}

inline SprFlag::SprFlag() {
    visible = 0;
    fadingOut = 0;
    fadeFrame = 0;
    spr = new Sprite(0x9E, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
}

clFlowRound::clFlowRound() {
    int first;
    short cup;
    int i;
    int base;
    int level;
    Sprite *spr;

    SpriteSystem_EnsureInit();
    cup = g_cupRoundResRow[g_cupId];
    SetSyncTarget(FLOW_ROUND);
    PreloadResource(g_cupBannerRes[cup]);
    PreloadResource(g_cupBannerRes[cup] + 12);
    PreloadResource(s_roundRes[cup][0].b);
    PreloadResource(s_roundRes[cup][0].b + 6);
    PreloadResource(s_roundRes[cup][0].a);
    PreloadResource(s_roundRes[cup][0].a + 9);
    PreloadResource(s_roundRes[cup][1].b);
    PreloadResource(s_roundRes[cup][1].b + 6);
    PreloadResource(s_roundRes[cup][1].a);
    PreloadResource(s_roundRes[cup][1].a + 9);
    PreloadResource(kCupPanelResIds[cup][0]);
    PreloadResource(kCupPanelResIds[cup][0] + 9);
    PreloadResource(RES_ROUND_1);
    PreloadResource(RES_ROUND_1_GLOW);
    PreloadResource(RES_ROUND_BANNER_YOSHI);
    PreloadResource(RES_ROUND_BANNER_GLOW);
    PreloadResource(RES_RING_GLOW);
    PreloadResource(RES_ROUND_BAR_CYAN);
    PreloadResource(RES_ROUND_BAR_GLOW);
    PreloadResource(RES_JOU_PEDALS_0);
    PreloadResource(RES_JOU_PEDALS_GLOW);
    PreloadResource(RES_JOU_DIGIT_0 + 1);
    PreloadResource(RES_JOU_DIGIT_1_GLOW);
    PreloadResource(RES_ROUND_PANEL);
    PreloadResource(RES_ROUND_PANEL_GLOW);
    first = 1;
    this->mode = g_roundIndex >= 4;
    this->unlocked = 0;
    base = this->mode == clFlowRound::ROUNDS_URA ? 4 : 0;
    for (i = 0; i < 4; i++) {
        this->slots[i].state = TILE_NONE;
        this->slots[i].step = 0;
        this->slots[i].frame = 0;
        this->slots[i].spr = 0;
        if (RoundIsUnlocked(&g_playerData, i + base)) {
            this->slots[i].variant = 0;
            this->unlocked++;
        } else if ((unsigned char)first) {
            this->slots[i].variant = 1;
            first = 0;
            this->unlocked++;
        } else {
            this->slots[i].variant = 2;
        }
        this->SetTileState(i, TILE_APPEAR);
    }
    this->round = 0;
    this->nextScene = -1;
    this->phase = clFlowRound::PHASE_OPEN;
    this->nextPhase = 0;
    this->phaseTimer = 0;
    this->spr28 = 0;
    this->sprEC = 0;
    this->modeFlag = 0;
    this->title = 0;
    this->titleState = 0;
    this->timerOn = 0;
    this->timeLeft = 20.0f;
    this->cupBannerAlpha = 0.0f;
    this->courseAlpha = 0.0f;
    this->mirrorLabelAlpha = 0.0f;
    this->spr28 = new Sprite(0x1C0, 1, 275.0f, 211.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 3; i >= 0; i--) {
        if (RoundIsUnlocked(&g_playerData, base + i) == 1) {
            this->round = i == 3 ? 3 : i + 1;
            break;
        }
    }
    level = 0;
    if (RoundIsUnlocked(&g_playerData, this->mode == clFlowRound::ROUNDS_URA ? 7 : 3) == 1) {
        level = 1;
    }
    if (RoundCupIsCompleted(&g_playerData, g_ccClass, g_cupId, this->mode == clFlowRound::ROUNDS_URA ? 1 : 0)) {
        level = 2;
    }
    this->cupPanel.resId = kCupPanelResIds[g_cupId - 1][level];
    this->cupPanel.Show(1212.0f, 187.0f, 1.0f);
    this->cupPanel.SetColor(-1);
    if (RoundIsUnlocked(&g_playerData, this->mode == clFlowRound::ROUNDS_URA ? 7 : 3) == 1) {
        this->sprEC = new Sprite(0x85, 1, 575.0f, 266.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    }
    this->guide = new Sprite(0x1DD, 0, -666.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    this->guide->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_ROUND_SELECT);
    if (this->mode == clFlowRound::ROUNDS_URA) {
        PreloadResource(RES_CARDINFO_URA_STAR);
        PreloadResource(RES_CARDINFO_URA_STAR_GLOW);
        spr = this->guide;
        spr->SetPos(-640.0f, 45.0f);
        this->modePanel.resId = RES_CARDINFO_URA_STAR;
        this->modePanel.Show(-612.0f, 45.0f, 1.0f);
    } else {
        this->modePanel.resId = RES_BLANK;
    }
    this->arrowLeft = new Sprite(0x9C, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    this->arrowRight = new Sprite(0x9C, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    this->showArrowLeft = 0;
    this->showArrowRight = 0;
    if (this->mode == clFlowRound::ROUNDS_URA) {
        this->modeFlag = new SprFlag;
    }
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    FlowTimer_Set(-1.0f);
    FlowCaption_Open(0x1B, this->mode, 0);
    FlowCaption_Decide(0);
    InitBGM();
    SetupBgSprites(1);
    CreateTitle(this);
    DebugPrintf("after_constructer\n");
    InitRumbleController(1);
}

clFlowRound::~clFlowRound() {
    SprFlag *owned;
    int i;

    DestroyRumbleController();
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    ReleaseResource(g_cupBannerRes[g_cupRoundResRow[g_cupId]]);
    ReleaseResource(g_roundMirrorLabels[0]);
    delete arrowRight;
    delete arrowLeft;
    delete sprEC;
    delete title;
    delete spr28;
    delete guide;
    {
        owned = modeFlag;

        if (owned != 0) {
            delete owned->spr;
            delete owned;
        }
    }
    for (i = 0; i < 4; i++) {
        delete slots[i].spr;
    }
    SpriteSystem_ReleaseResources();
}

/* One frame of the round select: PHASE_OPEN slides the cup and mode panels in
 * over 12 frames and fades in the rest, and at frame 30 starts the timer and
 * the lamp; PHASE_SELECT moves the choice with the wheel over the unlocked
 * rounds (the ura flag shows on the first two ura rounds) until CheckDecide
 * gives the next scene; PHASE_DECIDED fades the panels out and at 45 shows
 * the round's title; PHASE_CLOSE fades the rest and returns the next scene at
 * frame 45. Returns -1 until then. */
int clFlowRound::Update() {
    int prev;
    int next;
    int round;
    int anim;
    RoundResPair *res;
    float dy;
    float t;
    RoundSlot *slot;
    RoundPos *pos;
    SprFlag *flag;

    RumbleUpdate();
    if (this->nextPhase != 0) {
        this->phase++;
        this->nextPhase = 0;
    }
    this->phaseTimer++;
    switch (this->phase) {
    case PHASE_OPEN:
        if (this->phaseTimer <= 12) {
            t = (640.0f * (float)this->phaseTimer) / 12.0f;
            this->cupPanel.Show(1212.0f - t, 187.0f, 1.0f);
            if (this->guide != 0) {
                this->guide->x = -640.0f + t;
            }
            this->modePanel.Show(-612.0f + t, 45.0f, 1.0f);
        }
        if (this->phaseTimer >= 3 && this->phaseTimer <= 8) {
            this->cupBannerAlpha = (float)(this->phaseTimer - 3) / 5.0f;
        }
        if (this->phaseTimer >= 20 && this->phaseTimer <= 25) {
            t = ((float)this->phaseTimer - 20.0f) / 5.0f;
            if (this->spr28 != 0) {
                this->spr28->alpha = t;
            }
        }
        if (this->phaseTimer >= 25) {
            t = (float)(this->phaseTimer - 25) / 5.0f;
            if (this->sprEC != 0) {
                this->sprEC->alpha = t;
            }
            this->courseAlpha = t;
            this->mirrorLabelAlpha = t;
        }
        if (this->phaseTimer == 30) {
            this->SetTileState(this->round, TILE_SELECTED);
            FlowTimer_Set(this->timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            PlaceArrows(this);
            this->timerOn = 1;
            this->nextPhase = 1;
            SetRumbleOutput(0, 1);
            if (this->mode == clFlowRound::ROUNDS_URA && this->round <= 1) {
                flag = this->modeFlag;
                if (flag != 0) {
                    flag->ShowFlag();
                }
            }
        }
        break;
    case PHASE_SELECT:
        prev = this->round;
        if (teSingleton<clMenuInput>::GetInstance() != 0) {
            { clMenuInput *st = teSingleton<clMenuInput>::GetInstance(); this->round += st->dir; }
            if (this->round > this->unlocked - 1) {
                this->round = this->unlocked - 1;
            }
            if (this->round < 0) {
                this->round = 0;
            }
        }
        if (prev != this->round) {
            this->SetTileState(prev, TILE_UNSELECTED);
            this->SetTileState(this->round, TILE_SELECTED);
            PlaceArrows(this);
            SetTitle(this->round);
            PlaySelectChangeSE();
            flag = this->modeFlag;
            if (flag != 0) {
                if (this->mode == clFlowRound::ROUNDS_URA && this->round <= 1) {
                    if (flag->visible == 0) {
                        flag->ShowFlag();
                    }
                } else {
                    flag->Hide();
                }
            }
        }
        next = CheckDecide(this);
        if (next != -1) {
            for (int i = 0; i < 4; i++) {
                if (i == this->round) {
                    this->SetTileState(i, TILE_CHOSEN);
                } else {
                    this->SetTileState(i, TILE_DISMISS);
                }
            }
            delete this->spr28;
            FlowGuide_Close();
            g_flowHintFade = -1;
            this->spr28 = 0;
            this->phaseTimer = 0;
            this->timerOn = 0;
            this->nextPhase = 1;
        }
        break;
    case PHASE_DECIDED:
        if (this->phaseTimer <= 5) {
            t = 1.0f - (float)this->phaseTimer / 5.0f;
            if (this->sprEC != 0) {
                this->sprEC->alpha = t;
            }
            if (this->spr28 != 0) {
                this->spr28->alpha = t;
            }
            {
                unsigned char al = (int)(255.0f * t);
                unsigned int c = 0xFFFFFF00 | al;

                this->cupPanel.SetColor(c);
            }
        }
        if (this->phaseTimer >= 40) {
            t = 1.0f - (float)(this->phaseTimer - 40) / 5.0f;
            {
                unsigned char al = (int)(255.0f * t);
                unsigned int c = 0xFFFFFF00 | al;

                this->modePanel.SetColor(c);
            }
        }
        if (this->phaseTimer == 45) {
            this->guide->SetupAnim(0xC7, 1, 0);
            this->guide->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_ROUND_SELECT);
            this->SetTileState(this->round, TILE_LEAVE);
            FlowCaption_Exit();
            if (this->title != 0 && this->titleState == 1) {
                this->titleState = 2;
                this->title->SetupAnim(0x83, 0, 0);
                this->title->SetAnimParam(0x1970, s_roundTitle[g_cupRoundResRow[g_cupId]]);
                this->title->Preload();
            }
            this->phaseTimer = 0;
            this->nextPhase = 1;
            flag = this->modeFlag;
            if (flag != 0) {
                flag->Hide();
            }
            SetRumbleOutput(0, 0);
        }
        break;
    case PHASE_CLOSE:
        if (this->phaseTimer <= 5) {
            this->courseAlpha = 1.0f - (float)this->phaseTimer / 5.0f;
        }
        if (this->phaseTimer <= 6) {
            this->cupBannerAlpha = 1.0f - (float)this->phaseTimer / 6.0f;
        }
        if (this->phaseTimer <= 7) {
            this->mirrorLabelAlpha = 1.0f - (float)this->phaseTimer / 7.0f;
        }
        if (this->phaseTimer == 15) {
            this->guide->x = -24.0f;
        }
        if (this->phaseTimer == 45) {
            return this->nextScene;
        }
        break;
    }
    flag = this->modeFlag;
    if (flag != 0 && flag->visible != 0) {
        if (flag->fadeFrame <= 8) {
            if (flag->fadingOut == 0) {
                t = (float)flag->fadeFrame / 8.0f;
            } else {
                t = 1.0f - (float)flag->fadeFrame / 8.0f;
            }
            flag->spr->alpha = t;
            if (flag->fadeFrame++ == 8 && flag->fadingOut != 0) {
                flag->visible = 0;
                flag->fadingOut = 0;
            }
        }
        flag->spr->AdvanceAnim(0.0165f);
    }
    if (this->arrowLeft != 0) {
        this->arrowLeft->AdvanceAnim(0.0165f);
    }
    if (this->arrowRight != 0) {
        this->arrowRight->AdvanceAnim(0.0165f);
    }
    if (this->guide != 0) {
        this->guide->AdvanceAnim(0.0165f);
    }
    if (this->sprEC != 0) {
        this->sprEC->AdvanceAnim(0.0165f);
    }
    if (this->spr28 != 0) {
        this->spr28->AdvanceAnim(0.0165f);
    }
    for (int j = 0; j < 4; j++) {
        UpdateTile(this, j);
    }
    if (this->title != 0 && this->title->AdvanceAnim(0.0165f) == 0) {
        if (this->titleState == 0) {
            this->titleState++;
            SetTitle(this->titleIndex);
        }
        if (this->titleState == 2) {
            delete this->title;
            this->title = 0;
            this->titleState++;
        }
    }
    return -1;
}

void clFlowRound::Draw() {
    short cup;
    int i;

    if (this->guide != 0) {
        this->guide->Draw();
    }
    if (this->spr28 != 0) {
        this->spr28->Draw();
    }
    if (this->title != 0) {
        this->title->Draw();
    }
    if (this->sprEC != 0) {
        this->sprEC->Draw();
    }
    this->cupPanel.DrawOnce(5);
    this->modePanel.DrawOnce(5);

    cup = g_cupRoundResRow[g_cupId];
    SprSlot_Create((int)g_roundMirrorLabels[this->round], 5, 0, 0, 0);
    SprSlot_SetPos(137.0f, 368.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, this->mirrorLabelAlpha);
    SprSlot_Commit();

    SprSlot_Create((int)g_cupBannerRes[cup], 5, 0, 0, 0);
    SprSlot_SetPos(100.0f, 44.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, this->cupBannerAlpha);
    SprSlot_Commit();

    SprSlot_Create((int)(Course_GetNameSprite(g_cupId, this->round)), 5, 0, 0, 0);
    SprSlot_SetPos(214.0f, 398.0f);
    SprSlot_SetScale(0.9f, 0.9f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, this->courseAlpha);
    SprSlot_Commit();

    if (this->round % 2 == 0 && this->slots[this->round].spr != 0) {
        DrawSprite(this->slots[this->round].spr);
    }
    for (i = 0; i < 4; i++) {
        if (i != this->round && this->slots[i].spr != 0) {
            DrawSprite(this->slots[i].spr);
        }
    }
    if (this->round % 2 == 1 && this->slots[this->round].spr != 0) {
        DrawSprite(this->slots[this->round].spr);
    }
    if (this->modeFlag != 0 && this->modeFlag->visible != 0) {
        this->modeFlag->spr->Draw();
    }
    if (this->arrowLeft != 0 && this->showArrowLeft == 1) {
        this->arrowLeft->Draw();
    }
    if (this->arrowRight != 0 && this->showArrowRight == 1) {
        this->arrowRight->Draw();
    }
}

static int CheckDecide(clFlowRound *self) {
    int round;
    int next = self->nextScene;

    switch (next) {
    case -1:
        self->timeLeft -= 0.016666668f;
        GetInputManager()->GetPlayer(0);
        if (teSingleton<clMenuInput>::GetInstance()->held == 1 || self->timeLeft < 0.0f) {
            MenuInput_Disable();
            SetRumbleMode(0, RUMBLE_FLASH, 1);
            {
                int r = self->round;
                int base = 0;
                CupCourseEntry *p;

                if (self->mode == clFlowRound::ROUNDS_URA) {
                    base = 4;
                }
                round = r + base;
                p = CupCourse_GetRoundEntry(round);
                g_roundIndex = round;
                SetCourseParams(g_cupId, p->longRound, p->variant, p->reverse);
            }
            if (IsItemSelectAllowed()) {
                self->nextScene = FLOW_ITEM;
            } else {
                self->nextScene = FLOW_GP_PLEASE;
            }
            self->timeLeft = -1.0f;
            PlayDecideSE();
            self->showArrowLeft = 0;
            self->showArrowRight = 0;
        }
        FlowTimer_Set(self->timeLeft);
        next = self->nextScene;
        break;
    }
    return next;
}

/* SetTileState: sets one round tile's state and (re)creates its sprite. */
extern "C" {
int clFlowRound::SetTileState(int index, int state) {
    RoundSlot *slot = &this->slots[index];
    if (state == TILE_APPEAR) { if (slot->state != TILE_NONE) return 0; }
    else { if (slot->state == TILE_NONE) return 0; }
    slot->state = state;
    slot->step = 0;
    slot->frame = 0;
    switch (state) {
    case TILE_APPEAR:
        CreateTile(this, index, 0, 0.0f, 0.7f);
        break;
    case TILE_UNSELECTED:
        CreateTile(this, index, 15, 0.0f, 0.7f);
        slot->spr->SetLoop(1);
        break;
    case TILE_DISMISS:
        CreateTile(this, index, 12, 0.0f, 0.7f);
        break;
    case TILE_SELECTED:
        CreateTile(this, index, 9, 10.0f, 1.0f);
        slot->spr->SetLoop(1);
        break;
    case TILE_CHOSEN:
        CreateTile(this, index, 6, 10.0f, 1.0f);
        break;
    case TILE_LEAVE:
        CreateTile(this, index, 3, 0.0f, 0.7f);
        break;
    }
    return 1;
}
}

static void CreateTile(clFlowRound *self, int j, int base, float dy, float scale) {
    RoundSlot *slot = &self->slots[j];
    RoundPos *pos = &g_roundTilePos[j];
    RoundResPair *res = &s_roundRes[g_cupRoundResRow[g_cupId]][j];
    int anim = s_roundAnim[base + slot->variant];

    if (j == 2 || j == 4) {
        dy = -dy;
    }
    if (slot->spr == 0) {
        slot->spr = new Sprite(anim, 0, 0);
    } else {
        slot->spr->SetupAnim(anim, 0, 0);
    }
    switch (slot->variant) {
    case 0:
        slot->spr->SetAnimParam(RES_ROUND_1_SELECTED, pos->id0);
        slot->spr->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, res->b);
        break;
    case 1:
        slot->spr->SetAnimParam(RES_ROUND_1, pos->id1);
        slot->spr->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, res->b);
        break;
    case 2:
        slot->spr->SetAnimParam(RES_ROUND_1, pos->id1);
        slot->spr->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, res->b);
        break;
    }
    slot->spr->SetAnimParam(0x1A1E, res->a);
    slot->spr->Preload();
    slot->spr->SetPos(pos->x, pos->y + dy);
    slot->spr->SetScale(scale, scale);
}

static void UpdateTile(clFlowRound *self, int j) {
    RoundSlot *slot = &self->slots[j];

    if (slot->spr != 0 && slot->spr->AdvanceAnim(0.0165f) != 1) {
        switch (slot->state) {
        case TILE_APPEAR:
            if (slot->step == 0) {
                slot->frame++;
                slot->spr->x = (640.0f + g_roundTilePos[j].x) - (640.0f * (float)slot->frame) / 12.0f;
                if (slot->frame >= 12) {
                    slot->step++;
                    slot->spr->SetLoop(1);
                }
            }
            break;
        case TILE_CHOSEN:
            CreateTile(self, j, 0, 15.0f, 1.0f);
            slot->spr->SetLoop(1);
            break;
        case TILE_DISMISS:
        case TILE_LEAVE:
            delete slot->spr;
            slot->state = TILE_NONE;
            slot->spr = 0;
            break;
        }
    }
}

static void CreateTitle(clFlowRound *self) {
    if (self->title == 0) {
        self->titleState = 0;
        self->titleIndex = 0;
        self->title = new Sprite(0x84, 0, 0);
        self->title->SetAnimParam(0x1970, s_roundTitle[g_cupRoundResRow[g_cupId]]);
        self->title->Preload();
        self->title->SetPos(320.0f, 388.0f);
    }
}

static void PlaceArrows(clFlowRound *self) {
    self->showArrowLeft = 0;
    if (self->arrowLeft != 0) {
        self->arrowLeft->SetPos(kRoundArrows[self->round].lx, kRoundArrows[self->round].ly);
        self->arrowLeft->rot = 0.017453292519943295 * kRoundArrows[self->round].lrot;
        if (self->round != 0) {
            self->showArrowLeft = 1;
        }
    }
    self->showArrowRight = 0;
    if (self->arrowRight != 0) {
        self->arrowRight->SetPos(kRoundArrows[self->round].rx, kRoundArrows[self->round].ry);
        self->arrowRight->rot = 0.017453292519943295 * kRoundArrows[self->round].rrot;
        if (self->round != 3 && self->round < self->unlocked - 1) {
            self->showArrowRight = 1;
        }
    }
}
