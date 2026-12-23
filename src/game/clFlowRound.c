#include "game/clFlow.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/bitfields.h"
#include "game/types/PlayerData.h"
/* clFlowRound: the round (race 1-4) select flow of a cup.
 * A real polymorphic class with RTTI: the ctor stores the vtable between the
 * clFlowProcess base ctor and the ResCtrl member ctors, and -inline deferred
 * makes CW pool the compiler-generated vtable with the TU's .data.
 * Draw and Update stay C/asm functions that the vtable reaches by rename.
 */

#include "game/types/size_t.h"
#include "game/types/InputState.h"

#include "game/types/ResCtrl.h"

#include "game/types/Sprite.h"

struct SprFlag {
    Sprite *spr;
    unsigned char visible;
    unsigned char fadingOut; /* 0 fading in, 1 fading out (over 8 frames) */
    int fadeFrame;
    inline SprFlag();
};

#include "game/types/clFlowRound.h"

void *operator new(size_t size);
void operator delete(void *p);

extern "C" {
void DebugPrintf(const char *fmt, ...);
void PreloadResource(int id);
unsigned char RoundCupIsCompleted(PlayerData *data, int cc, int cup, int mirror);
unsigned char RoundIsUnlocked(PlayerData *data, int round);
void SetSyncTarget(int);
int RoundTiles_SetState(clFlowRound *self, int i, int flag);
extern int g_ccClass;
extern int g_cupId;
extern InputState *g_pInputState;
extern int g_roundIndex;
extern PlayerData g_playerData;
short GetCourseShortIdByCupAndMirror(int cup, int mirror);
void SpriteHandle_DrawOnce(void *obj, int layer);
void MemoryManager_TimedFree(void *);
void ReleaseResource(int);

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

static inline InputState *input_state(void) {
    InputState *state = g_pInputState;

    if (state == 0) {
        return 0;
    }
    return state;
}

static inline void input_reset(void) {
    if (input_state() != 0) {
        InputState *state = input_state();

        state->enabled = 0;
        state->held = 0;
        state->edge = 0;
    }
}

extern "C" {
static inline void DrawSprite(void *spr) {
    if (spr != 0) {
        SpriteAnim_Draw((Sprite *)spr);
    }
}

}
#include "game/types/CupCourseEntry.h"
extern "C" {
void *GetInputManager(void);
void InputMgr_GetPlayer(void *mgr, int idx);
unsigned char IsItemSelectAllowed(void);
void SetCourseParams(int cup, int longRound, int variant, int reverse);
extern signed char g_flowHintFade;
extern signed char g_flowHintVariant;
}

static inline void SetPos(Sprite *spr, float x, float y) {
    spr->x = x;
    spr->y = y;
}

static inline void SetScale(Sprite *spr, float x, float y) {
    spr->scaleX = x;
    spr->scaleY = y;
}

/* ASSUMED function boundaries. The file is written from the constructor down
 * and -inline deferred compiles it from the bottom up, which gives the .text
 * order (RoundTiles_SetState, Draw, Update, destructor, constructor). The
 * float pool shows what else was compiled on the way: the literals of
 * PlaceArrows, CreateTitle and UpdateTile come before those of
 * RoundTiles_SetState, and those of CheckDecide between it and Draw. So these
 * were ordinary functions (not `inline`): each was compiled where it stands,
 * expanded into its only callers by automatic inlining, and its own copy was
 * dropped by the linker. CreateTile has no literal of its own; it is the body
 * RoundTiles_SetState and UpdateTile share. The names are ours. */
static void PlaceArrows(clFlowRound *self);
static void CreateTitle(clFlowRound *self);
static int CheckDecide(clFlowRound *self);
static void UpdateTile(clFlowRound *self, int j);
static void CreateTile(clFlowRound *self, int j, int base, float dy, float scale);

static inline void SetTitle(clFlowRound *self, int idx) {
    if (self->title != 0 && self->titleState == 1) {
        self->titleIndex = idx;
        Sprite_SetupAnim(self->title, 0x1BF, 0, 0);
        Sprite_SetAnimParam(self->title, 0x1970, s_roundTitle[g_cupRoundResRow[g_cupId]]);
        SpriteAnim_Preload(self->title);
        SpriteAnim_SetFlag(self->title, 1);
    }
}

static inline void ShowFlag(SprFlag *flag) {
    if (flag->visible != 1 || flag->fadingOut != 0) {
        flag->visible = 1;
        flag->fadingOut = 0;
        flag->fadeFrame = 0;
    }
}

static inline void HideFlag(SprFlag *flag) {
    if (flag->visible != 0 && flag->fadingOut != 1) {
        flag->fadingOut = 1;
        flag->fadeFrame = 0;
    }
}


inline SprFlag::SprFlag() {
    visible = 0;
    fadingOut = 0;
    fadeFrame = 0;
    spr = new Sprite(0x9E, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
}

clFlowRound::clFlowRound() {
#define self this
    int first;
    short cup;
    int i;
    int base;
    int level;
    Sprite *spr;

    SpriteSystem_EnsureInit();
    cup = g_cupRoundResRow[g_cupId];
    SetSyncTarget(0x1B);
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
    PreloadResource(0x194C);
    PreloadResource(0x195E);
    PreloadResource(0x196F);
    PreloadResource(0x197C);
    PreloadResource(0x1DEC);
    PreloadResource(0x195B);
    PreloadResource(0x196D);
    PreloadResource(0x1863);
    PreloadResource(0x18BA);
    PreloadResource(0x1843);
    PreloadResource(0x189A);
    PreloadResource(0x196E);
    PreloadResource(0x197B);
    first = 1;
    self->mode = g_roundIndex >= 4;
    self->unlocked = 0;
    base = self->mode == 1 ? 4 : 0;
    for (i = 0; i < 4; i++) {
        self->slots[i].state = 0;
        self->slots[i].step = 0;
        self->slots[i].frame = 0;
        self->slots[i].spr = 0;
        if (RoundIsUnlocked(&g_playerData, i + base)) {
            self->slots[i].variant = 0;
            self->unlocked++;
        } else if ((unsigned char)first) {
            self->slots[i].variant = 1;
            first = 0;
            self->unlocked++;
        } else {
            self->slots[i].variant = 2;
        }
        RoundTiles_SetState(self, i, 1);
    }
    self->round = 0;
    self->nextScene = -1;
    self->phase = 0;
    self->nextPhase = 0;
    self->phaseTimer = 0;
    self->spr28 = 0;
    self->sprEC = 0;
    self->modeFlag = 0;
    self->title = 0;
    self->titleState = 0;
    self->timerOn = 0;
    self->timeLeft = 20.0f;
    self->cupBannerAlpha = 0.0f;
    self->courseAlpha = 0.0f;
    self->mirrorLabelAlpha = 0.0f;
    self->spr28 = new Sprite(0x1C0, 1, 275.0f, 211.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 3; i >= 0; i--) {
        if (RoundIsUnlocked(&g_playerData, base + i) == 1) {
            self->round = i == 3 ? 3 : i + 1;
            break;
        }
    }
    level = 0;
    if (RoundIsUnlocked(&g_playerData, self->mode == 1 ? 7 : 3) == 1) {
        level = 1;
    }
    if (RoundCupIsCompleted(&g_playerData, g_ccClass, g_cupId, self->mode == 1 ? 1 : 0)) {
        level = 2;
    }
    self->cupPanel.resId = kCupPanelResIds[g_cupId - 1][level];
    self->cupPanel.flag = 1;
    self->cupPanel.x = 1212.0f;
    self->cupPanel.y = 187.0f;
    self->cupPanel.z = 1.0f;
    self->cupPanel.SetColor(-1);
    if (RoundIsUnlocked(&g_playerData, self->mode == 1 ? 7 : 3) == 1) {
        self->sprEC = new Sprite(0x85, 1, 575.0f, 266.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    }
    self->sprF0 = new Sprite(0x1DD, 0, (-666.0f), 45.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    Sprite_SetAnimParam(self->sprF0, 0x1AD4, 0x1AE4);
    if (self->mode == 1) {
        PreloadResource(0x15F4);
        PreloadResource(0x15FE);
        spr = self->sprF0;
        spr->x = (-640.0f);
        spr->y = 45.0f;
        self->modePanel.resId = 0x15F4;
        self->modePanel.flag = 1;
        self->modePanel.x = (-612.0f);
        self->modePanel.y = 45.0f;
        self->modePanel.z = 1.0f;
    } else {
        self->modePanel.resId = 0x1ECD;
    }
    self->arrowLeft = new Sprite(0x9C, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    self->arrowRight = new Sprite(0x9C, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    self->showArrowLeft = 0;
    self->showArrowRight = 0;
    if (self->mode == 1) {
        self->modeFlag = new SprFlag;
    }
    if (input_state() != 0) {
        InputState *state = input_state();

        state->enabled = 1;
        state->held = 0;
        state->edge = 0;
    }
    FlowTimer_Set((-1.0f));
    FlowCaption_Open(0x1B, self->mode, 0);
    FlowCaption_Decide(0);
    InitBGM();
    SetupBgSprites(1);
    CreateTitle(self);
    DebugPrintf("after_constructer\n");
    InitRumbleController(1);
}
#undef self

clFlowRound::~clFlowRound() {
    SprFlag *owned;
    int i;

    DestroyRumbleController();
    input_reset();
    FlowTimer_Set((-1.0f));
    ReleaseResource(g_cupBannerRes[g_cupRoundResRow[g_cupId]]);
    ReleaseResource(g_roundMirrorLabels[0]);
    Sprite_Destroy(arrowRight, 1);
    Sprite_Destroy(arrowLeft, 1);
    Sprite_Destroy(sprEC, 1);
    Sprite_Destroy(title, 1);
    Sprite_Destroy(spr28, 1);
    Sprite_Destroy(sprF0, 1);
    {
        owned = modeFlag;

        if (owned != 0) {
            Sprite_Destroy(owned->spr, 1);
            MemoryManager_TimedFree(owned);
        }
    }
    for (i = 0; i < 4; i++) {
        Sprite_Destroy(slots[i].spr, 1);
    }
    SpriteSystem_ReleaseResources();
}

int clFlowRound::Update() {
    clFlowRound *self = this;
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
    if (self->nextPhase != 0) {
        self->phase++;
        self->nextPhase = 0;
    }
    self->phaseTimer++;
    switch (self->phase) {
    case 0:
        if (self->phaseTimer <= 12) {
            t = (640.0f * (float)self->phaseTimer) / 12.0f;
            self->cupPanel.Show(1212.0f - t, 187.0f, 1.0f);
            if (self->sprF0 != 0) {
                self->sprF0->x = (-640.0f) + t;
            }
            self->modePanel.Show((-612.0f) + t, 45.0f, 1.0f);
        }
        if (self->phaseTimer >= 3 && self->phaseTimer <= 8) {
            self->cupBannerAlpha = (float)(self->phaseTimer - 3) / 5.0f;
        }
        if (self->phaseTimer >= 20 && self->phaseTimer <= 25) {
            t = ((float)self->phaseTimer - 20.0f) / 5.0f;
            if (self->spr28 != 0) {
                self->spr28->alpha = t;
            }
        }
        if (self->phaseTimer >= 25) {
            t = (float)(self->phaseTimer - 25) / 5.0f;
            if (self->sprEC != 0) {
                self->sprEC->alpha = t;
            }
            self->courseAlpha = t;
            self->mirrorLabelAlpha = t;
        }
        if (self->phaseTimer == 30) {
            RoundTiles_SetState(self, self->round, 4);
            FlowTimer_Set(self->timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            PlaceArrows(self);
            self->timerOn = 1;
            self->nextPhase = 1;
            SetRumbleOutput(0, 1);
            if (self->mode == 1 && self->round <= 1) {
                flag = self->modeFlag;
                if (flag != 0) {
                    ShowFlag(flag);
                }
            }
        }
        break;
    case 1:
        prev = self->round;
        if (input_state() != 0) {
            { InputState *st = input_state(); self->round += st->dir; }
            if (self->round > self->unlocked - 1) {
                self->round = self->unlocked - 1;
            }
            if (self->round < 0) {
                self->round = 0;
            }
        }
        if (prev != self->round) {
            RoundTiles_SetState(self, prev, 2);
            RoundTiles_SetState(self, self->round, 4);
            PlaceArrows(self);
            SetTitle(self, self->round);
            PlaySelectChangeSE();
            flag = self->modeFlag;
            if (flag != 0) {
                if (self->mode == 1 && self->round <= 1) {
                    if (flag->visible == 0) {
                        ShowFlag(flag);
                    }
                } else {
                    HideFlag(flag);
                }
            }
        }
        next = CheckDecide(self);
        if (next != -1) {
            for (int i = 0; i < 4; i++) {
                if (i == self->round) {
                    RoundTiles_SetState(self, i, 5);
                } else {
                    RoundTiles_SetState(self, i, 3);
                }
            }
            Sprite_Destroy(self->spr28, 1);
            FlowGuide_Close();
            g_flowHintFade = -1;
            self->spr28 = 0;
            self->phaseTimer = 0;
            self->timerOn = 0;
            self->nextPhase = 1;
        }
        break;
    case 2:
        if (self->phaseTimer <= 5) {
            t = 1.0f - (float)self->phaseTimer / 5.0f;
            if (self->sprEC != 0) {
                self->sprEC->alpha = t;
            }
            if (self->spr28 != 0) {
                self->spr28->alpha = t;
            }
            {
                unsigned char al = (int)(255.0f * t);
                unsigned int c = 0xFFFFFF00 | al;

                self->cupPanel.SetColor(c);
            }
        }
        if (self->phaseTimer >= 40) {
            t = 1.0f - (float)(self->phaseTimer - 40) / 5.0f;
            {
                unsigned char al = (int)(255.0f * t);
                unsigned int c = 0xFFFFFF00 | al;

                self->modePanel.SetColor(c);
            }
        }
        if (self->phaseTimer == 45) {
            Sprite_SetupAnim(self->sprF0, 0xC7, 1, 0);
            Sprite_SetAnimParam(self->sprF0, 0x1AD4, 0x1AE4);
            RoundTiles_SetState(self, self->round, 6);
            FlowCaption_Exit();
            if (self->title != 0 && self->titleState == 1) {
                self->titleState = 2;
                Sprite_SetupAnim(self->title, 0x83, 0, 0);
                Sprite_SetAnimParam(self->title, 0x1970, s_roundTitle[g_cupRoundResRow[g_cupId]]);
                SpriteAnim_Preload(self->title);
            }
            self->phaseTimer = 0;
            self->nextPhase = 1;
            flag = self->modeFlag;
            if (flag != 0) {
                HideFlag(flag);
            }
            SetRumbleOutput(0, 0);
        }
        break;
    case 3:
        if (self->phaseTimer <= 5) {
            self->courseAlpha = 1.0f - (float)self->phaseTimer / 5.0f;
        }
        if (self->phaseTimer <= 6) {
            self->cupBannerAlpha = 1.0f - (float)self->phaseTimer / 6.0f;
        }
        if (self->phaseTimer <= 7) {
            self->mirrorLabelAlpha = 1.0f - (float)self->phaseTimer / 7.0f;
        }
        if (self->phaseTimer == 15) {
            self->sprF0->x = (-24.0f);
        }
        if (self->phaseTimer == 45) {
            return self->nextScene;
        }
        break;
    }
    flag = self->modeFlag;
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
        Sprite_AdvanceAnim(flag->spr, 0.0165f);
    }
    if (self->arrowLeft != 0) {
        Sprite_AdvanceAnim(self->arrowLeft, 0.0165f);
    }
    if (self->arrowRight != 0) {
        Sprite_AdvanceAnim(self->arrowRight, 0.0165f);
    }
    if (self->sprF0 != 0) {
        Sprite_AdvanceAnim(self->sprF0, 0.0165f);
    }
    if (self->sprEC != 0) {
        Sprite_AdvanceAnim(self->sprEC, 0.0165f);
    }
    if (self->spr28 != 0) {
        Sprite_AdvanceAnim(self->spr28, 0.0165f);
    }
    for (int j = 0; j < 4; j++) {
        UpdateTile(self, j);
    }
    if (self->title != 0 && Sprite_AdvanceAnim(self->title, 0.0165f) == 0) {
        if (self->titleState == 0) {
            self->titleState++;
            SetTitle(self, self->titleIndex);
        }
        if (self->titleState == 2) {
            Sprite_Destroy(self->title, 1);
            self->title = 0;
            self->titleState++;
        }
    }
    return -1;
}

void clFlowRound::Draw() {
    clFlowRound *self = this;
    short cup;
    int i;

    if (self->sprF0 != 0) {
        SpriteAnim_Draw(self->sprF0);
    }
    if (self->spr28 != 0) {
        SpriteAnim_Draw(self->spr28);
    }
    if (self->title != 0) {
        SpriteAnim_Draw(self->title);
    }
    if (self->sprEC != 0) {
        SpriteAnim_Draw(self->sprEC);
    }
    SpriteHandle_DrawOnce(&self->cupPanel, 5);
    SpriteHandle_DrawOnce(&self->modePanel, 5);

    cup = g_cupRoundResRow[g_cupId];
    SprSlot_Create((int)g_roundMirrorLabels[self->round], 5, 0, 0, 0);
    SprSlot_SetPos(137.0f, 368.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, self->mirrorLabelAlpha);
    SprSlot_Commit();

    SprSlot_Create((int)g_cupBannerRes[cup], 5, 0, 0, 0);
    SprSlot_SetPos(100.0f, 44.0f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, self->cupBannerAlpha);
    SprSlot_Commit();

    SprSlot_Create((int)(GetCourseShortIdByCupAndMirror(g_cupId, self->round)), 5, 0, 0, 0);
    SprSlot_SetPos(214.0f, 398.0f);
    SprSlot_SetScale(0.9f, 0.9f);
    SprSlot_SetColor(1.0f, 1.0f, 1.0f, self->courseAlpha);
    SprSlot_Commit();

    if (self->round % 2 == 0 && self->slots[self->round].spr != 0) {
        DrawSprite(self->slots[self->round].spr);
    }
    for (i = 0; i < 4; i++) {
        if (i != self->round && self->slots[i].spr != 0) {
            DrawSprite(self->slots[i].spr);
        }
    }
    if (self->round % 2 == 1 && self->slots[self->round].spr != 0) {
        DrawSprite(self->slots[self->round].spr);
    }
    if (self->modeFlag != 0 && self->modeFlag->visible != 0) {
        SpriteAnim_Draw(self->modeFlag->spr);
    }
    if (self->arrowLeft != 0 && self->showArrowLeft == 1) {
        SpriteAnim_Draw(self->arrowLeft);
    }
    if (self->arrowRight != 0 && self->showArrowRight == 1) {
        SpriteAnim_Draw(self->arrowRight);
    }
}



static int CheckDecide(clFlowRound *self) {
    int round;
    int next = self->nextScene;

    switch (next) {
    case -1:
        self->timeLeft -= 0.016666668f;
        InputMgr_GetPlayer(GetInputManager(), 0);
        if (input_state()->held == 1 || self->timeLeft < 0.0f) {
            input_reset();
            SetRumbleMode(0, 1, 1);
            {
                int r = self->round;
                int base = 0;
                CupCourseEntry *p;

                if (self->mode == 1) {
                    base = 4;
                }
                round = r + base;
                p = CupCourse_GetRoundEntry(round);
                g_roundIndex = round;
                SetCourseParams(g_cupId, p->longRound, p->variant, p->reverse);
            }
            if (IsItemSelectAllowed()) {
                self->nextScene = 0x21;
            } else {
                self->nextScene = 0x25;
            }
            self->timeLeft = (-1.0f);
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

/* RoundTiles_SetState: sets one round tile's state and (re)creates its sprite. */
extern "C" {
int RoundTiles_SetState(clFlowRound *self, int index, int state) {
    RoundSlot *slot = &self->slots[index];
    if (state == 1) { if (slot->state != 0) return 0; }
    else { if (slot->state == 0) return 0; }
    slot->state = state;
    slot->step = 0;
    slot->frame = 0;
    switch (state) {
    case 1:
        CreateTile(self, index, 0, 0.0f, 0.7f);
        break;
    case 2:
        CreateTile(self, index, 15, 0.0f, 0.7f);
        SpriteAnim_SetFlag(slot->spr, 1);
        break;
    case 3:
        CreateTile(self, index, 12, 0.0f, 0.7f);
        break;
    case 4:
        CreateTile(self, index, 9, 10.0f, 1.0f);
        SpriteAnim_SetFlag(slot->spr, 1);
        break;
    case 5:
        CreateTile(self, index, 6, 10.0f, 1.0f);
        break;
    case 6:
        CreateTile(self, index, 3, 0.0f, 0.7f);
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
        Sprite_SetupAnim(slot->spr, anim, 0, 0);
    }
    switch (slot->variant) {
    case 0:
        Sprite_SetAnimParam(slot->spr, 0x1951, pos->id0);
        Sprite_SetAnimParam(slot->spr, 0x19B0, res->b);
        break;
    case 1:
        Sprite_SetAnimParam(slot->spr, 0x194C, pos->id1);
        Sprite_SetAnimParam(slot->spr, 0x19B0, res->b);
        break;
    case 2:
        Sprite_SetAnimParam(slot->spr, 0x194C, pos->id1);
        Sprite_SetAnimParam(slot->spr, 0x19B0, res->b);
        break;
    }
    Sprite_SetAnimParam(slot->spr, 0x1A1E, res->a);
    SpriteAnim_Preload(slot->spr);
    SetPos(slot->spr, pos->x, pos->y + dy);
    SetScale(slot->spr, scale, scale);
}

static void UpdateTile(clFlowRound *self, int j) {
    RoundSlot *slot = &self->slots[j];

    if (slot->spr != 0 && Sprite_AdvanceAnim(slot->spr, 0.0165f) != 1) {
        switch (slot->state) {
        case 1:
            if (slot->step == 0) {
                slot->frame++;
                slot->spr->x = (640.0f + g_roundTilePos[j].x) - (640.0f * (float)slot->frame) / 12.0f;
                if (slot->frame >= 12) {
                    slot->step++;
                    SpriteAnim_SetFlag(slot->spr, 1);
                }
            }
            break;
        case 5:
            CreateTile(self, j, 0, 15.0f, 1.0f);
            SpriteAnim_SetFlag(slot->spr, 1);
            break;
        case 3:
        case 6:
            Sprite_Destroy(slot->spr, 1);
            slot->state = 0;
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
        Sprite_SetAnimParam(self->title, 0x1970, s_roundTitle[g_cupRoundResRow[g_cupId]]);
        SpriteAnim_Preload(self->title);
        SetPos(self->title, 320.0f, 388.0f);
    }
}

static void PlaceArrows(clFlowRound *self) {
    self->showArrowLeft = 0;
    if (self->arrowLeft != 0) {
        SetPos(self->arrowLeft, kRoundArrows[self->round].lx, kRoundArrows[self->round].ly);
        self->arrowLeft->rot = 0.017453292519943295 * kRoundArrows[self->round].lrot;
        if (self->round != 0) {
            self->showArrowLeft = 1;
        }
    }
    self->showArrowRight = 0;
    if (self->arrowRight != 0) {
        SetPos(self->arrowRight, kRoundArrows[self->round].rx, kRoundArrows[self->round].ry);
        self->arrowRight->rot = 0.017453292519943295 * kRoundArrows[self->round].rrot;
        if (self->round != 3 && self->round < self->unlocked - 1) {
            self->showArrowRight = 1;
        }
    }
}
