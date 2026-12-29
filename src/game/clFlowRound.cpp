/* clFlowRound (0x801C9288..0x801CB620): the round (race 1-4) select flow of
 * a cup. A polymorphic class with RTTI: the ctor stores the vtable between
 * the clFlowProcess base ctor and the ResCtrl member ctors, and -inline
 * deferred makes CW pool the compiler-generated vtable with the TU's .data.
 */
#include "game/SpriteAnimIds.h"
#include "game/clFlow.h"
#include "game/GameIds.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/PlayerData.h"

#include "game/types/size_t.h"

#include "game/types/ResCtrl.h"
#include "game/types/clFlowRound.h"
#include "game/types/operator_new.h"
#include "game/types/CupCourseEntry.h"
#include "game/ItemSelectAllowed.h"
#include "game/Debug.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/CourseUiTables.h"
#include "game/InputMgr.h"

struct SprFlag {
    Sprite *spr;
    unsigned char visible;
    unsigned char fadingOut; /* 0 fading in, 1 fading out (over 8 frames) */
    int fadeFrame;
    inline SprFlag();
    void ShowFlag();
    void Hide();
};

extern "C" {
/* === .data 0x8049AE70..0x8049AFD0 === */
struct RoundPos {
    short id0;
    short id1;
    float x;
    float y;
};

RoundPos g_roundTilePos[4] = {
    { RES_ROUND_1_SELECTED, RES_ROUND_1, 84.0f, 200.0f },
    { RES_ROUND_2_SELECTED, RES_ROUND_2, 208.0f, 260.0f },
    { RES_ROUND_3_SELECTED, RES_ROUND_3, 323.0f, 200.0f },
    { RES_ROUND_4_SELECTED, RES_ROUND_4, 456.0f, 260.0f }
};
struct RoundResPair {
    short a;
    short b;
};

static RoundResPair s_roundRes[8][4] = {
    { { RES_ROUND_THUMB_YI_1, RES_COURSE_MAPSEL_YI_1 },
      { RES_ROUND_THUMB_YI_2, RES_COURSE_MAPSEL_YI_2 },
      { RES_ROUND_THUMB_YI_1, RES_COURSE_MAPSEL_YI_1 },
      { RES_ROUND_THUMB_YI_2, RES_COURSE_MAPSEL_YI_2 } },
    { { RES_ROUND_THUMB_MR_1, RES_COURSE_MAPSEL_MR_1 },
      { RES_ROUND_THUMB_MR_2, RES_COURSE_MAPSEL_MR_2 },
      { RES_ROUND_THUMB_MR_1, RES_COURSE_MAPSEL_MR_1 },
      { RES_ROUND_THUMB_MR_2, RES_COURSE_MAPSEL_MR_2 } },
    { { RES_ROUND_THUMB_DN_1, RES_COURSE_MAPSEL_DN_1 },
      { RES_ROUND_THUMB_DN_2, RES_COURSE_MAPSEL_DN_2 },
      { RES_ROUND_THUMB_DN_1, RES_COURSE_MAPSEL_DN_1 },
      { RES_ROUND_THUMB_DN_2, RES_COURSE_MAPSEL_DN_2 } },
    { { RES_ROUND_THUMB_DK_1, RES_COURSE_MAPSEL_DK_1 },
      { RES_ROUND_THUMB_DK_2, RES_COURSE_MAPSEL_DK_2 },
      { RES_ROUND_THUMB_DK_1, RES_COURSE_MAPSEL_DK_1 },
      { RES_ROUND_THUMB_DK_2, RES_COURSE_MAPSEL_DK_2 } },
    { { RES_ROUND_THUMB_WC_1, RES_COURSE_MAPSEL_WC_1 },
      { RES_ROUND_THUMB_WC_2, RES_COURSE_MAPSEL_WC_2 },
      { RES_ROUND_THUMB_WC_1, RES_COURSE_MAPSEL_WC_1 },
      { RES_ROUND_THUMB_WC_2, RES_COURSE_MAPSEL_WC_2 } },
    { { RES_ROUND_THUMB_PC_1, RES_COURSE_MAPSEL_PC_1 },
      { RES_ROUND_THUMB_PC_2, RES_COURSE_MAPSEL_PC_2 },
      { RES_ROUND_THUMB_PC_1, RES_COURSE_MAPSEL_PC_1 },
      { RES_ROUND_THUMB_PC_2, RES_COURSE_MAPSEL_PC_2 } },
    { { RES_ROUND_THUMB_KP_1, RES_COURSE_MAPSEL_KP_1 },
      { RES_ROUND_THUMB_KP_2, RES_COURSE_MAPSEL_KP_2 },
      { RES_ROUND_THUMB_KP_1, RES_COURSE_MAPSEL_KP_1 },
      { RES_ROUND_THUMB_KP_2, RES_COURSE_MAPSEL_KP_2 } },
    { { RES_ROUND_THUMB_RB_1, RES_COURSE_MAPSEL_RB_1 },
      { RES_ROUND_THUMB_RB_2, RES_COURSE_MAPSEL_RB_2 },
      { RES_ROUND_THUMB_RB_1, RES_COURSE_MAPSEL_RB_1 },
      { RES_ROUND_THUMB_RB_2, RES_COURSE_MAPSEL_RB_2 } }
};
static int s_roundB0[4] = { 0, 0, 0, 0 };
/* The first animation of each look of a tile; a look has one per variant. */
enum {
    ROUND_ANIM_IDLE = 0,
    ROUND_ANIM_LEAVE = 3,
    ROUND_ANIM_CHOSEN = 6,
    ROUND_ANIM_SELECTED = 9,
    ROUND_ANIM_DISMISS = 12,
    ROUND_ANIM_UNSELECTED = 15
};
static int s_roundAnim[18] = {
    SPR_TAB_C_ROUNDIMG_STD, SPR_TAB_ROUNDIMG_STD, SPR_TAB_N_ROUNDIMG_STD,
    SPR_ANI_C_ROUNDIMG_SEL_END, SPR_ANI_ROUNDIMG_SEL_END, SPR_ANI_C_ROUNDIMG_SEL_END,
    SPR_ANI_C_ROUNDIMG_SEL_OK, SPR_ANI_ROUNDIMG_SEL_OK, SPR_ANI_C_ROUNDIMG_SEL_OK,
    SPR_ANI_C_ROUNDIMG_SEL_LOOP, SPR_ANI_ROUNDIMG_SEL_LOOP, SPR_ANI_C_ROUNDIMG_SEL_LOOP,
    SPR_ANI_C_ROUNDIMG_NONSEL_END, SPR_ANI_ROUNDIMG_NONSEL_END, SPR_ANI_N_ROUNDIMG_NONSEL_END,
    SPR_TAB_C_ROUNDIMG_NONSEL_LOOP, SPR_TAB_ROUNDIMG_NONSEL_LOOP, SPR_TAB_N_ROUNDIMG_NONSEL_LOOP
};
static short s_roundTitle[10] = {
    RES_ROUND_BANNER_YI, RES_ROUND_BANNER_MR, RES_ROUND_BANNER_DN, RES_ROUND_BANNER_DK, RES_ROUND_BANNER_WC,
    RES_ROUND_BANNER_PC, RES_ROUND_BANNER_KP, RES_ROUND_BANNER_RB, 0, 0
};
short g_cupRoundResRow[10] = {
    -1, 1, 3, 4, 5, 6, 7, 0,
    2, 0
};
short g_cupBannerRes[8] = {
    RES_CUP_LOGO_YI, RES_CUP_LOGO_MR, RES_CUP_LOGO_DN, RES_CUP_LOGO_DK, RES_CUP_LOGO_WC, RES_CUP_LOGO_PC,
    RES_CUP_LOGO_KP, RES_CUP_LOGO_RB
};

/* === .sdata 0x806CFDF0 (RTTI objects follow) === */
short g_roundMirrorLabels[4] = { RES_ROUND_MIRROR_1, RES_ROUND_MIRROR_2, RES_ROUND_MIRROR_3, RES_ROUND_MIRROR_4 };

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
    { RES_ROUND_CHALLENGE_MR_LOCKED, RES_ROUND_CHALLENGE_MR_OPEN, RES_ROUND_CHALLENGE_MR_CLEARED }, /* CUP_MR */
    { RES_ROUND_CHALLENGE_DK_LOCKED, RES_ROUND_CHALLENGE_DK_OPEN, RES_ROUND_CHALLENGE_DK_CLEARED }, /* CUP_DK */
    { RES_ROUND_CHALLENGE_WC_LOCKED, RES_ROUND_CHALLENGE_WC_OPEN, RES_ROUND_CHALLENGE_WC_CLEARED }, /* CUP_WC */
    { RES_ROUND_CHALLENGE_PC_LOCKED, RES_ROUND_CHALLENGE_PC_OPEN, RES_ROUND_CHALLENGE_PC_CLEARED }, /* CUP_PC */
    { RES_ROUND_CHALLENGE_KP_LOCKED, RES_ROUND_CHALLENGE_KP_OPEN, RES_ROUND_CHALLENGE_KP_CLEARED }, /* CUP_KP */
    { RES_ROUND_CHALLENGE_RB_LOCKED, RES_ROUND_CHALLENGE_RB_OPEN, RES_ROUND_CHALLENGE_RB_CLEARED }, /* CUP_RB */
    { RES_ROUND_CHALLENGE_YI_LOCKED, RES_ROUND_CHALLENGE_YI_OPEN, RES_ROUND_CHALLENGE_YI_CLEARED }, /* CUP_YI */
    { RES_ROUND_CHALLENGE_DN_LOCKED, RES_ROUND_CHALLENGE_DN_OPEN, RES_ROUND_CHALLENGE_DN_CLEARED } /* CUP_DN */
};
/* Left and right arrow position and angle around each round tile. */
const RoundArrow kRoundArrows[4] = {
    { 0.0f, 0.0f, 0.0f, 144.0f, 204.0f, -40.0f }, { 124.0f, 195.0f, 150.0f, 260.0f, 195.0f, 40.0f },
    { 254.0f, 204.0f, -150.0f, 388.0f, 204.0f, -40.0f }, { 384.0f, 195.0f, 150.0f, 0.0f, 0.0f, 0.0f },
};

static inline void DrawSprite(Sprite *spr) {
    if (spr != 0) {
        spr->Draw();
    }
}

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

inline void clFlowRound::SetTitle(int idx) {
    if (title != 0 && titleState == 1) {
        titleIndex = idx;
        title->SetupAnim(SPR_TAB_ROUNDINFO_BASE, 0, 0);
        title->SetAnimParam(RES_ROUND_BANNER_MR, s_roundTitle[g_cupRoundResRow[g_cupId]]);
        title->Preload();
        title->SetLoop(1);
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
    spr = new Sprite(SPR_ANI_SP_REVERSE_ICON, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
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
    /* Original slip: cup is the course-select row, but kCupPanelResIds
     * goes by g_cupId - 1 (see cupPanel below), so this preloads another
     * cup's locked panel (original_bugs.md). */
    PreloadResource(kCupPanelResIds[cup][0]);
    PreloadResource(kCupPanelResIds[cup][0] + 9);
    PreloadResource(RES_ROUND_1);
    PreloadResource(RES_ROUND_1_GLOW);
    PreloadResource(RES_ROUND_BANNER_YI);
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
    mode = g_roundIndex >= 4;
    unlocked = 0;
    base = mode == clFlowRound::ROUNDS_URA ? 4 : 0;
    for (i = 0; i < 4; i++) {
        slots[i].state = TILE_NONE;
        slots[i].step = 0;
        slots[i].frame = 0;
        slots[i].spr = 0;
        if (g_playerData.RoundIsUnlocked(i + base)) {
            slots[i].variant = 0;
            unlocked++;
        } else if ((unsigned char)first) {
            slots[i].variant = 1;
            first = 0;
            unlocked++;
        } else {
            slots[i].variant = 2;
        }
        SetTileState(i, TILE_APPEAR);
    }
    round = 0;
    nextScene = -1;
    phase = clFlowRound::PHASE_OPEN;
    nextPhase = 0;
    phaseTimer = 0;
    roundLine = 0;
    challengeMsg = 0;
    modeFlag = 0;
    title = 0;
    titleState = 0;
    timerOn = 0;
    timeLeft = 20.0f;
    cupBannerAlpha = 0.0f;
    courseAlpha = 0.0f;
    mirrorLabelAlpha = 0.0f;
    roundLine = new Sprite(SPR_TAB_ROUNDSEL_LINE, 1, 275.0f, 211.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 3; i >= 0; i--) {
        if (g_playerData.RoundIsUnlocked(base + i) == 1) {
            round = i == 3 ? 3 : i + 1;
            break;
        }
    }
    level = 0;
    if (g_playerData.RoundIsUnlocked(mode == clFlowRound::ROUNDS_URA ? 7 : 3) == 1) {
        level = 1;
    }
    if (g_playerData.RoundCupIsCompleted(g_ccClass, g_cupId, mode == clFlowRound::ROUNDS_URA ? 1 : 0)) {
        level = 2;
    }
    cupPanel.resId = kCupPanelResIds[g_cupId - 1][level];
    cupPanel.Show(1212.0f, 187.0f, 1.0f);
    cupPanel.SetColor(-1);
    if (g_playerData.RoundIsUnlocked(mode == clFlowRound::ROUNDS_URA ? 7 : 3) == 1) {
        challengeMsg = new Sprite(SPR_ANI_ROUNDSEL_MSG_CHOK, 1, 575.0f, 266.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    }
    guide = new Sprite(SPR_TAB_TITLE_FONT_LOOP, 0, -666.0f, 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    guide->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_ROUND_SELECT);
    if (mode == clFlowRound::ROUNDS_URA) {
        PreloadResource(RES_CARDINFO_URA_STAR);
        PreloadResource(RES_CARDINFO_URA_STAR_GLOW);
        spr = guide;
        spr->SetPos(-640.0f, 45.0f);
        modePanel.resId = RES_CARDINFO_URA_STAR;
        modePanel.Show(-612.0f, 45.0f, 1.0f);
    } else {
        modePanel.resId = RES_BLANK;
    }
    arrowLeft = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    arrowRight = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    showArrowLeft = 0;
    showArrowRight = 0;
    if (mode == clFlowRound::ROUNDS_URA) {
        modeFlag = new SprFlag;
    }
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    FlowTimer_Set(-1.0f);
    FlowCaption_Open(FLOW_ROUND, mode, 0);
    FlowCaption_Decide(0);
    InitBGM();
    SetupBgSprites(1);
    CreateTitle();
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
    delete challengeMsg;
    delete title;
    delete roundLine;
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
    RoundResPair *res;
    float t;
    RoundSlot *slot;
    RoundPos *pos;
    SprFlag *flag;

    RumbleUpdate();
    if (nextPhase != 0) {
        phase++;
        nextPhase = 0;
    }
    phaseTimer++;
    switch (phase) {
    case PHASE_OPEN:
        if (phaseTimer <= 12) {
            t = (640.0f * (float)phaseTimer) / 12.0f;
            cupPanel.Show(1212.0f - t, 187.0f, 1.0f);
            if (guide != 0) {
                guide->x = -640.0f + t;
            }
            modePanel.Show(-612.0f + t, 45.0f, 1.0f);
        }
        if (phaseTimer >= 3 && phaseTimer <= 8) {
            cupBannerAlpha = (float)(phaseTimer - 3) / 5.0f;
        }
        if (phaseTimer >= 20 && phaseTimer <= 25) {
            t = ((float)phaseTimer - 20.0f) / 5.0f;
            if (roundLine != 0) {
                roundLine->alpha = t;
            }
        }
        if (phaseTimer >= 25) {
            t = (float)(phaseTimer - 25) / 5.0f;
            if (challengeMsg != 0) {
                challengeMsg->alpha = t;
            }
            courseAlpha = t;
            mirrorLabelAlpha = t;
        }
        if (phaseTimer == 30) {
            SetTileState(this->round, TILE_SELECTED);
            FlowTimer_Set(timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            PlaceArrows();
            timerOn = 1;
            nextPhase = 1;
            SetRumbleOutput(0, 1);
            if (mode == clFlowRound::ROUNDS_URA && this->round <= 1) {
                flag = modeFlag;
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
            if (this->round > unlocked - 1) {
                this->round = unlocked - 1;
            }
            if (this->round < 0) {
                this->round = 0;
            }
        }
        if (prev != this->round) {
            SetTileState(prev, TILE_UNSELECTED);
            SetTileState(this->round, TILE_SELECTED);
            PlaceArrows();
            SetTitle(this->round);
            PlaySelectChangeSE();
            flag = modeFlag;
            if (flag != 0) {
                if (mode == clFlowRound::ROUNDS_URA && this->round <= 1) {
                    if (flag->visible == 0) {
                        flag->ShowFlag();
                    }
                } else {
                    flag->Hide();
                }
            }
        }
        next = CheckDecide();
        if (next != -1) {
            for (int i = 0; i < 4; i++) {
                if (i == this->round) {
                    SetTileState(i, TILE_CHOSEN);
                } else {
                    SetTileState(i, TILE_DISMISS);
                }
            }
            delete roundLine;
            FlowGuide_Close();
            g_flowHintFade = -1;
            roundLine = 0;
            phaseTimer = 0;
            timerOn = 0;
            nextPhase = 1;
        }
        break;
    case PHASE_DECIDED:
        if (phaseTimer <= 5) {
            t = 1.0f - (float)phaseTimer / 5.0f;
            if (challengeMsg != 0) {
                challengeMsg->alpha = t;
            }
            if (roundLine != 0) {
                roundLine->alpha = t;
            }
            {
                unsigned char al = (int)(255.0f * t);
                unsigned int c = 0xFFFFFF00 | al;

                cupPanel.SetColor(c);
            }
        }
        if (phaseTimer >= 40) {
            t = 1.0f - (float)(phaseTimer - 40) / 5.0f;
            {
                unsigned char al = (int)(255.0f * t);
                unsigned int c = 0xFFFFFF00 | al;

                modePanel.SetColor(c);
            }
        }
        if (phaseTimer == 45) {
            guide->SetupAnim(SPR_ANI_TITLE_FONT_END, 1, 0);
            guide->SetAnimParam(RES_TITLE_CARD_QUESTION, RES_TITLE_ROUND_SELECT);
            SetTileState(this->round, TILE_LEAVE);
            FlowCaption_Exit();
            if (title != 0 && titleState == 1) {
                titleState = 2;
                title->SetupAnim(SPR_ANI_ROUNDINFO_BASE_END, 0, 0);
                title->SetAnimParam(RES_ROUND_BANNER_MR, s_roundTitle[g_cupRoundResRow[g_cupId]]);
                title->Preload();
            }
            phaseTimer = 0;
            nextPhase = 1;
            flag = modeFlag;
            if (flag != 0) {
                flag->Hide();
            }
            SetRumbleOutput(0, 0);
        }
        break;
    case PHASE_CLOSE:
        if (phaseTimer <= 5) {
            courseAlpha = 1.0f - (float)phaseTimer / 5.0f;
        }
        if (phaseTimer <= 6) {
            cupBannerAlpha = 1.0f - (float)phaseTimer / 6.0f;
        }
        if (phaseTimer <= 7) {
            mirrorLabelAlpha = 1.0f - (float)phaseTimer / 7.0f;
        }
        if (phaseTimer == 15) {
            guide->x = -24.0f;
        }
        if (phaseTimer == 45) {
            return nextScene;
        }
        break;
    }
    flag = modeFlag;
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
    if (arrowLeft != 0) {
        arrowLeft->AdvanceAnim(0.0165f);
    }
    if (arrowRight != 0) {
        arrowRight->AdvanceAnim(0.0165f);
    }
    if (guide != 0) {
        guide->AdvanceAnim(0.0165f);
    }
    if (challengeMsg != 0) {
        challengeMsg->AdvanceAnim(0.0165f);
    }
    if (roundLine != 0) {
        roundLine->AdvanceAnim(0.0165f);
    }
    for (int j = 0; j < 4; j++) {
        UpdateTile(j);
    }
    if (title != 0 && title->AdvanceAnim(0.0165f) == 0) {
        if (titleState == 0) {
            titleState++;
            SetTitle(titleIndex);
        }
        if (titleState == 2) {
            delete title;
            title = 0;
            titleState++;
        }
    }
    return -1;
}

/* Draws the panels, the round label ("mirror" in ura), the cup banner and
 * the course name, then the four tiles with the selected one over the
 * others: on top for the lower tiles (1, 3), first for the upper ones. */
void clFlowRound::Draw() {
    short cup;
    int i;

    if (guide != 0) {
        guide->Draw();
    }
    if (roundLine != 0) {
        roundLine->Draw();
    }
    if (title != 0) {
        title->Draw();
    }
    if (challengeMsg != 0) {
        challengeMsg->Draw();
    }
    cupPanel.DrawOnce(5);
    modePanel.DrawOnce(5);

    cup = g_cupRoundResRow[g_cupId];
    SprSlot_Create((int)g_roundMirrorLabels[round], 5, 0, 0, 0);
    SprSlot_SetPos(137.0f, 368.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, mirrorLabelAlpha);
    SprSlot_Commit();

    SprSlot_Create((int)g_cupBannerRes[cup], 5, 0, 0, 0);
    SprSlot_SetPos(100.0f, 44.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, cupBannerAlpha);
    SprSlot_Commit();

    SprSlot_Create((int)(Course_GetNameSprite(g_cupId, round)), 5, 0, 0, 0);
    SprSlot_SetPos(214.0f, 398.0f);
    SprSlot_SetScale(0.9f, 0.9f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, courseAlpha);
    SprSlot_Commit();

    if (round % 2 == 0 && slots[round].spr != 0) {
        DrawSprite(slots[round].spr);
    }
    for (i = 0; i < 4; i++) {
        if (i != round && slots[i].spr != 0) {
            DrawSprite(slots[i].spr);
        }
    }
    if (round % 2 == 1 && slots[round].spr != 0) {
        DrawSprite(slots[round].spr);
    }
    if (modeFlag != 0 && modeFlag->visible != 0) {
        modeFlag->spr->Draw();
    }
    if (arrowLeft != 0 && showArrowLeft == 1) {
        arrowLeft->Draw();
    }
    if (arrowRight != 0 && showArrowRight == 1) {
        arrowRight->Draw();
    }
}

/* On the decide button or when the 20 seconds run out, sets the course of
 * the selected round (ura rounds are 4..7) and moves on to the item screen
 * or the race prompt. Returns the next flow, -1 while undecided. */
int clFlowRound::CheckDecide() {
    int round;
    int next = nextScene;

    switch (next) {
    case -1:
        timeLeft -= 1.0f / 60.0f;
        GetInputManager()->GetPlayer(0);  /* result unused */
        if (teSingleton<clMenuInput>::GetInstance()->held == 1 || timeLeft < 0.0f) {
            MenuInput_Disable();
            SetRumbleMode(0, RUMBLE_FLASH, 1);
            {
                int r = this->round;
                int base = 0;
                CupCourseEntry *p;

                if (mode == clFlowRound::ROUNDS_URA) {
                    base = 4;
                }
                round = r + base;
                p = CupCourse_GetRoundEntry(round);
                g_roundIndex = round;
                SetCourseParams(g_cupId, p->longRound, p->variant, p->reverse);
            }
            if (IsItemSelectAllowed()) {
                nextScene = FLOW_ITEM;
            } else {
                nextScene = FLOW_GP_PLEASE;
            }
            timeLeft = -1.0f;
            PlayDecideSE();
            showArrowLeft = 0;
            showArrowRight = 0;
        }
        FlowTimer_Set(timeLeft);
        next = nextScene;
        break;
    }
    return next;
}

/* Sets one round tile's state and (re)creates its sprite; APPEAR only on
 * an empty tile, the others only on a shown one (0 otherwise). */
int clFlowRound::SetTileState(int index, int state) {
    RoundSlot *slot = &slots[index];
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
    slot->step = 0;
    slot->frame = 0;
    switch (state) {
    case TILE_APPEAR:
        CreateTile(index, ROUND_ANIM_IDLE, 0.0f, 0.7f);
        break;
    case TILE_UNSELECTED:
        CreateTile(index, ROUND_ANIM_UNSELECTED, 0.0f, 0.7f);
        slot->spr->SetLoop(1);
        break;
    case TILE_DISMISS:
        CreateTile(index, ROUND_ANIM_DISMISS, 0.0f, 0.7f);
        break;
    case TILE_SELECTED:
        CreateTile(index, ROUND_ANIM_SELECTED, 10.0f, 1.0f);
        slot->spr->SetLoop(1);
        break;
    case TILE_CHOSEN:
        CreateTile(index, ROUND_ANIM_CHOSEN, 10.0f, 1.0f);
        break;
    case TILE_LEAVE:
        CreateTile(index, ROUND_ANIM_LEAVE, 0.0f, 0.7f);
        break;
    }
    return 1;
}

/* (Re)creates tile j's sprite with animation base (+ the tile's variant)
 * and puts the round number and course map in it, dy above its place. */
void clFlowRound::CreateTile(int j, int base, float dy, float scale) {
    RoundSlot *slot = &slots[j];
    RoundPos *pos = &g_roundTilePos[j];
    RoundResPair *res = &s_roundRes[g_cupRoundResRow[g_cupId]][j];
    int anim = s_roundAnim[base + slot->variant];

    /* Original bug: there is no tile 4, so of the upper tiles (0 and 2)
     * only tile 2 is flipped (original_bugs.md). */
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
        slot->spr->SetAnimParam(RES_COURSE_MAPSEL_MR_1, res->b);
        break;
    case 1:
        slot->spr->SetAnimParam(RES_ROUND_1, pos->id1);
        slot->spr->SetAnimParam(RES_COURSE_MAPSEL_MR_1, res->b);
        break;
    case 2:
        slot->spr->SetAnimParam(RES_ROUND_1, pos->id1);
        slot->spr->SetAnimParam(RES_COURSE_MAPSEL_MR_1, res->b);
        break;
    }
    slot->spr->SetAnimParam(RES_ROUND_THUMB_MR_1, res->a);
    slot->spr->Preload();
    slot->spr->SetPos(pos->x, pos->y + dy);
    slot->spr->SetScale(scale, scale);
}

/* Steps a tile: APPEAR slides it in from the right over 12 frames, CHOSEN
 * goes on to the raised loop, DISMISS and LEAVE free it at the end. */
void clFlowRound::UpdateTile(int j) {
    RoundSlot *slot = &slots[j];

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
            CreateTile(j, ROUND_ANIM_IDLE, 15.0f, 1.0f);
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

void clFlowRound::CreateTitle() {
    if (title == 0) {
        titleState = 0;
        titleIndex = 0;
        title = new Sprite(SPR_ANI_ROUNDINFO_BASE_START, 0, 0);
        title->SetAnimParam(RES_ROUND_BANNER_MR, s_roundTitle[g_cupRoundResRow[g_cupId]]);
        title->Preload();
        title->SetPos(320.0f, 388.0f);
    }
}

/* Puts the arrows beside the selected round: the left one from round 2
 * on, the right one while a later round is unlocked. */
void clFlowRound::PlaceArrows() {
    showArrowLeft = 0;
    if (arrowLeft != 0) {
        arrowLeft->SetPos(kRoundArrows[round].lx, kRoundArrows[round].ly);
        arrowLeft->rot = 0.017453292519943295 * kRoundArrows[round].lrot;
        if (round != 0) {
            showArrowLeft = 1;
        }
    }
    showArrowRight = 0;
    if (arrowRight != 0) {
        arrowRight->SetPos(kRoundArrows[round].rx, kRoundArrows[round].ry);
        arrowRight->rot = 0.017453292519943295 * kRoundArrows[round].rrot;
        if (round != 3 && round < unlocked - 1) {
            showArrowRight = 1;
        }
    }
}
