
/* sdata symbols referenced from asm */
/*
 * 0x801477BC..0x801493B0: clCSResultChallenge, the challenge-mode result
 * panel (score, record digits and the cup labels), with the record panel's
 * sprite set (HudResSet) and the ResTrio holder it draws with.
 */

#include "game/GameIds.h"
#include "game/KartPreview.h"
#include "game/clsound/ClSound.h"
#include "game/types/VObj.h"
#include "game/types/PlayerData.h"

#include "game/types/LapSlot.h"

#include "game/types/LapCtrl.h"

#include "game/types/clYTaskInterface.h"

#include "game/types/Spark.h"

struct HudResSet;

extern "C" {
#include "game/GetLangText.h"
#include "game/SpriteHandle.h"
#include "game/TextRenderer_Draw.h"
#include "game/clGame.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/LUT_Trig.h"
/* MSL's <stdlib.h> is not on the game units' include path */
int rand(void);
extern void CardName_ReleaseTexture();
#include "game/StrPcbDevice.h"
#include "game/CoinMilage.h"
#include "game/Debug.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern unsigned long strlen(const char *);

}

/* The record panel's sprite set, as real classes: the constructor
 * (the HudResSet constructor) builds the member arrays itself and its exception table
 * names their destructors (game/types/HudResSet.h). */
#include "game/types/ResCtrl.h"

/* The same as ResCtrl::SetColor, written as a loop (it compiles differently). */
static inline void HudRes_FillColors(ResCtrl *r, unsigned int c) {
    int j;
    for (j = 0; j < 4; j++) {
        r->colors[j] = c;
    }
}

/* ResTrio's destructor is this file's: its copy lies at the end of the main
 * .text, behind the HudResSet constructor that needs it. */
#define RESTRIO_EXTERN_DTOR
#include "game/types/ResTrio.h"
inline ResTrio::~ResTrio() {}
#include "game/types/clCSResultChallenge.h"
#include "game/types/TextManager.h"
#include "game/types/HudResSet.h"

#include "game/types/clInputInterface.h"

#include "game/types/RankSlot.h"

#include "game/types/clResultTask.h"

#include "game/types/clCSModel.h"

#include "game/types/ConfettiField.h"

#include "game/types/clCpop.h"

static inline clCTaskInterface *CreateCpopSuccess(int layer) {
    return new clCpopSuccess(layer, 0);
}
static inline clCTaskInterface *CreateCpopFail(int layer) {
    return new clCpopFail(layer, 0);
}

/* The text ids shown before and after the score (GetLangText). */
struct ScoreTextIds {
    int before;
    int after;
};

/* .rodata 0x80362778..0x80362858 (record HUD). */
extern const float clCSResultChallenge_rodata_80362778[3] = {0.0f, 0.0f, 0.0f};
static const float sRecordModelPos[3] = {0.0f, 0.0f, -5.0f};
extern const ScoreTextIds g_challengeScoreTextIds[8] = {
    {0, 0}, {0x8D, 0x92}, {0x8E, 0x93}, {0x8E, 0x93},
    {0x8F, 0x94}, {0, 0}, {0x8B, 0x90}, {0x8C, 0x91},
};
static const short sRecordDigitTex[10] = {
    0x23E7, 0x23E9, 0x23EB, 0x23ED, 0x23EF, 0x23F1, 0x23F3, 0x23F5, 0x23F7, 0x23F9,
};
/* PtrHolder's destructor is this unit's, read from a file of its own just in
 * front of the functions: its .text is the unit's last and it is the last
 * function generated. */
#include "src/game/clCSResultChallenge_holders.inc"
#include "game/BootDispatcher.h"
#include "game/clCSResultChallenge.h"

/* The unit defers code generation (-inline deferred, -sym on): the functions
 * are written highest address first. clCSResultChallenge's table, record and
 * names are written first, with its inline Finish, in front of every
 * function and string literal; the functions of the included files (Finish,
 * TextManager's constructor, the HudResSet holder's destructor, PtrHolder's
 * destructor) get .text sections of their own behind the main file's, in the
 * order their bodies are first read. */

static inline unsigned int HudColor_SetAlpha(unsigned int c, int a) {
    return (c & ~0xFF) | (unsigned char)a;
}
static inline int HudColor_SetAlpha(int c, int a) {
    return (c & ~0xFF) | (unsigned char)a;
}

static inline void HudTail_SetScale(HudResSet *o, float sx, float sy) {
    for (int i = 0; i < 3; i++) {
        o->tail.res[i].scaleX = sx;
        o->tail.res[i].scaleY = sy;
    }
}

inline void ResTrio::Draw(int layer) {
    SpriteHandle_DrawOnce(&this->res[0], layer);
    SpriteHandle_DrawOnce(&this->res[1], layer);
    SpriteHandle_DrawOnce(&this->res[2], layer);
}

inline void HudResSet_Draw(HudResSet *res) {
    int i;
    void *ctx = TextRenderer_GetInstance();
    (&res->tail)->Draw(res->layer);
    for (i = 0; i < 3; i++) {
        TextRenderer_Draw(ctx, &res->texts[i], res->layer);
    }
    for (i = 0; i < 11; i++) {
        SpriteHandle_DrawOnce(&res->res[i], res->layer);
    }
}

inline void Record_DrawSparks(clCSResultChallenge *self) {
    int i;
    for (i = 0; i < 5; i++) {
        if (self->sparks[i].life >= 0) {
            float a = 1.0f - self->sparks[i].life / 10.0f;
            ((self->sparkModel.p))->SetScreenPos(self->sparks[i].x, self->sparks[i].y);
            ((self->sparkModel.p))->SetAlpha(a);
            float sc = 0.1f * a;
            ((self->sparkModel.p))->SetScale(sc, sc, sc);
            self->sparkModel.p->Draw();
        }
    }
}

/* ASSUMED function boundaries: the steps of Update. The float pool starts
 * with 90 and the int-to-float constant (Record_SpawnSpark), then 180, 0
 * (Record_WaitExit) and 160 (Record_WaitIntro), in front of the HudManager
 * functions' literals; the rise's 60 200 550 30 70 108 0.75 138 stand
 * between HudResSet::AnimExtra's and Draw's. -inline deferred
 * compiles the file from the bottom up, so these were ordinary functions at
 * those places, expanded into Update by automatic inlining and dropped by
 * the linker. The names are ours. */
static void Record_SpawnSpark(clCSResultChallenge *self);
static void Record_Rise(clCSResultChallenge *self);
static void Record_WaitIntro(clCSResultChallenge *self);
static void Record_WaitExit(clCSResultChallenge *self);

HudResSet::HudResSet(int coins, int score, int ly) : HudResState(ly) {
    int idx;
    int i;
    short v;
    /* The record digits go through an int: a short temporary would add a sign
     * extension after each table load, the backend's constant propagation
     * would then run its dead-load pass, and the loop counter's unused
     * "li 0" would be gone before scheduling (docs/regalloc_patterns.md,
     * HudResSet section). */
    int t;
    DebugPrintf("Param : %d, Coin : %d\n", score, coins);
    idx = g_cupId - 8;
    tail.res[0].resId = 0x1D56;
    tail.res[1].resId = 0x1D57;
    tail.res[2].resId = 0x1D58;
    tail.res[0].Show(156.5f, 360.0f, 1.0f);
    tail.res[1].Show(412.5f, 360.0f, 1.0f);
    tail.res[2].Show(576.0f, 360.0f, 1.0f);
    tail.res[0].scaleX = 1.0f;
    tail.res[0].scaleY = 0.0f;
    tail.res[1].scaleX = 1.0f;
    tail.res[1].scaleY = 0.0f;
    tail.res[2].scaleX = 1.0f;
    tail.res[2].scaleY = 0.0f;
    res[0].resId = 0x16D8;
    res[0].Show(535.0f, 380.0f, 1.0f);
    v = coins / 10 + 0x14BA;
    if (coins / 10 == 0) v = 0x1ECD;
    res[1].resId = v;
    res[1].Show(400.0f, 375.0f, 1.0f);
    res[3].resId = v;
    res[3].Show(400.0f, 375.0f, 1.0f);
    res[3].mode = RESCTRL_TEV_TINT;
    v = coins % 10 + 0x14BA;
    res[2].resId = v;
    res[2].Show(450.0f, 375.0f, 1.0f);
    res[4].resId = v;
    res[4].Show(450.0f, 375.0f, 1.0f);
    res[4].mode = RESCTRL_TEV_TINT;
    t = sRecordDigitTex[score / 100];
    if (score / 100 == 0) t = 0x1ECD;
    res[5].resId = (short)t;
    res[8].resId = (short)t;
    res[8].mode = RESCTRL_TEV_TINT;
    t = sRecordDigitTex[(score / 10) % 10];
    if (score / 10 == 0) t = 0x1ECD;
    res[6].resId = (short)t;
    res[9].resId = (short)t;
    res[9].mode = RESCTRL_TEV_TINT;
    t = sRecordDigitTex[score % 10];
    res[7].resId = t;
    res[10].resId = t;
    res[10].mode = RESCTRL_TEV_TINT;
    for (i = 0; i < 11; i++) {
        HudRes_FillColors(&res[i], 0xFFFFFF00);
    }
    texts[0].SetTexture(GetLangText(0x8A, -1));
    texts[0].SetPos(80.0f, 380.0f);
    if (idx == 1 || idx == 6) {
        skipCheck = 0;
        texts[1].SetTexture("");
        texts[2].SetTexture("");
        for (int i = 5; i < 11; i++) {
            res[i].resId = 0x1ECD;
        }
        texts[0].SetPos(80.0f, 360.0f);
        res[1].Show(400.0f, 355.0f, 1.0f);
        res[3].Show(400.0f, 355.0f, 1.0f);
        res[2].Show(450.0f, 355.0f, 1.0f);
        res[4].Show(450.0f, 355.0f, 1.0f);
        res[0].Show(535.0f, 360.0f, 1.0f);
    } else {
        float w = isEnglishVersion() == 0 ? 12.0f : 20.0f;
        int len1, len2, n, m, total;
        float x0, x;
        skipCheck = 1;
        len1 = strlen(GetLangText(g_challengeScoreTextIds[idx - 1].before, -1));
        len2 = strlen(GetLangText(g_challengeScoreTextIds[idx - 1].after, -1));
        n = 1;
        if (score / 10 > 0) n = 2;
        if (score / 100 > 0) n = 3;
        m = n;
        if (!isEnglishVersion()) m = n * 2;
        x0 = 320.0f - 0.5f * (w * (float)(len1 + m + len2 + 1));
        texts[1].SetPos(x0, 330.0f);
        x = (float)(len1 + 1) * w + x0;
        switch (n) {
        case 3:
            res[5].Show(x, 330.0f, 1.0f);
            res[8].Show(x, 330.0f, 1.0f);
            x += (float)m * w / (float)n;
        case 2:
            res[6].Show(x, 330.0f, 1.0f);
            res[9].Show(x, 330.0f, 1.0f);
            x += (float)m * w / (float)n;
        case 1:
            res[7].Show(x, 330.0f, 1.0f);
            res[10].Show(x, 330.0f, 1.0f);
            x += (float)m * w / (float)n;
        }
        texts[2].SetPos(x, 330.0f);
        texts[1].SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].before, -1));
        texts[2].SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].after, -1));
    }
    if (isEnglishVersion() == 1) {
        texts[0].advance = -4.0f;
    }
    for (i = 0; i < 3; i++) {
        texts[i].color = 0xFFFFFF00;
        texts[i].font = 1;
        texts[i].ApplyAlign();
    }
}

clCSResultChallenge::clCSResultChallenge(int ly, unsigned char act, int score, int id)
    : clCTaskInterface(id), active(act), layer(ly), state(STATE_COUNT), t(0.0f), score(score),
      coinModel(new clCSModel((void *)"mario_coin.dat", 0)), sparkModel(new clCSModel((void *)"k_kira13.dat", 1)),
      confetti(new ConfettiField), counter(0), step(new HudResSet(Clamp_Int(GetChallengeCoins(), 0, 15), score, ly)) {
    int i;
    glow = 0;
    if (active == 1) {
        counter = CreateCpopSuccess(layer);
    } else {
        counter = CreateCpopFail(layer);
    }
    coinModel.p->SetScreenScale(0.0f, 1.0f);
    coinModel.p->SetScale(0.1f, 0.1f, 0.1f);
    coinModel.p->SetPos(sRecordModelPos[0], sRecordModelPos[1], sRecordModelPos[2]);
    sparkModel.p->SetScreenScale(0.0f, 1.0f);
    sparkModel.p->SetScale(0.1f, 0.1f, 0.1f);
    sparkModel.p->SetPos(sRecordModelPos[0], sRecordModelPos[1], sRecordModelPos[2]);
    cx = 320.0f;
    cy = 700.0f;
    rot = 0.0f;
    rotSpeed = 0.0f;
    for (i = 0; i < 5; i++) {
        sparks[i].life = -1;
    }
}

clCSResultChallenge::~clCSResultChallenge() {
    delete confetti;
    counter->Finish();
    CardName_ReleaseTexture();
    ReleaseResource(0x16D8);
    ReleaseResource(0x14BA);
    ReleaseResource(0x16D1);
    ReleaseResource(0x16D2);
}

void clCSResultChallenge::Update() {
    int i;
    switch (this->state) {
    case STATE_COUNT:
        if (this->counter->CanUpdate() == 1) {
            this->counter->Update();
        }
        if (this->counter->finishState >= 2) {
            this->t = 0.0f;
            this->state = STATE_RECORD;
            if (g_cupId == CUP_KP_CHALLENGE && this->active == 1) {
                this->state = STATE_INTRO_WAIT;
            }
            if (!IsCardValid()) {
                this->state = STATE_EXIT_WAIT;
            }
        }
        break;
    case STATE_INTRO_WAIT:
        Record_WaitIntro(this);
        break;
    case STATE_RECORD:
        Record_Rise(this);
        break;
    case STATE_HUD:
        TickHud();
        break;
    case STATE_EXIT_WAIT:
        Record_WaitExit(this);
        break;
    case STATE_DONE:
        this->finishState = 1;
        return;
    }
    this->rot += this->rotSpeed;
    if (this->rot > 360.0f) {
        this->rot -= 360.0f;
    }
    for (i = 0; i < 5; i++) {
        if (this->sparks[i].life >= 0) {
            this->sparks[i].y += 4.0f;
            if (++this->sparks[i].life > 10) {
                this->sparks[i].life = -1;
            }
        }
    }
    if (this->active == 1) {
        this->confetti->Update();
    }
    this->t += 1.0f;
}

void clCSResultChallenge::Draw() {
    ResCtrl rc;
    rc.SetColor(this->glow);
    rc.mode = RESCTRL_TEV_COLOR;
    rc.SetSize(640.0f, 480.0f);
    rc.Show(320.0f, 240.0f, 1.0f);
    SpriteHandle_DrawOnce(&rc, this->layer);
    SpriteHandle_DrawSingleLayer(this->layer);
    if (this->state == STATE_COUNT && this->counter->CanDraw() == 1) {
        this->counter->Draw();
    }
    if (IsCardValid() == 1 && this->active == 1) {
        this->confetti->Draw();
    }
    HudResSet_Draw(this->step.p);
    ((this->coinModel.p))->SetScreenPos(this->cx, this->cy);
    ((this->coinModel.p))->SetRotationY(0.017453292f * this->rot);
    this->coinModel.p->Draw();
    Record_DrawSparks(this);
}

static void Record_Rise(clCSResultChallenge *self) {
    float t = self->t;
    int frame = (int)t;
    if (t < 60.0f) {
        self->cy = 550.0f * LUTTrig_CosDeg(90.0f * (t / 60.0f)) + 200.0f;
        self->rotSpeed = 30.0f;
        if ((frame & 3) == 0) {
            Record_SpawnSpark(self);
        }
    } else if (t < 70.0f) {
        if ((frame & 3) == 0) {
            Record_SpawnSpark(self);
        }
    } else if (t < 108.0f) {
        self->rotSpeed -= 0.75f;
    } else if (t < 138.0f) {
        self->glow += 3;
    } else {
        self->t = 0.0f;
        self->state = clCSResultChallenge::STATE_HUD;
    }
}

/* The panel's functions are inline: Update and the two Anim steps are over the
 * compiler's size limit for expansion, so each stays a function, and so does
 * TickHud, whose size counts theirs (docs/thread_tips.md, "the 30 statement
 * rule"). */
inline void HudResSet::SetScale(int first, int end, float scale) {
    for (int i = first; i < end; i++) {
        res[i].SetScale(scale);
    }
}

inline void HudResSet::SetColor(int first, int end, unsigned int color) {
    for (int i = first; i < end; i++) {
        res[i].SetColor(color);
    }
}

inline void HudResSet::AnimExtra() {
    if (timer < 20) {
        float t = timer / 20.0f;
        int a = (int)(3.0f * (255.0f * t));
        if (a > 255) {
            a = 255;
        }
        float s = 0.2f * t + 1.0f;
        SetScale(5, 9, s);
        unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
        SetColor(5, 11, color);
    } else if (timer >= 30) {
        if (timer < 45) {
            int a = (int)(255.0f * (1.0f - (timer - 30) / 15.0f));
            float s = 0.2f * (1.0f - (timer - 30) / 15.0f) + 1.0f;
            SetScale(5, 9, s);
            SetColor(5, 8, 0xFFFFFFFF);
            unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
            SetColor(8, 11, color);
        } else if (timer >= 90) {
            state = HUD_RESULT;
            timer = 0;
        }
    }
}

inline void HudResSet::AnimResult() {
    if (1 == timer) {
        SoundMgr_Play(0x71);
    }
    if (timer < 20) {
        float t = timer / 20.0f;
        int a = (int)(3.0f * (255.0f * t));
        if (a > 255) {
            a = 255;
        }
        float s = 0.2f * t + 1.1f;
        SetScale(1, 5, s);
        unsigned int color;
        color = HudColor_SetAlpha(0xFFFFFF00, a);
        SetColor(1, 5, color);
    } else if (timer >= 30) {
        if (timer < 45) {
            float t = (timer - 30) / 15.0f;
            int a = (int)(255.0f * (t = 1.0f - t));
            float s = 0.2f * t + 1.1f;
            SetScale(1, 5, s);
            SetColor(1, 3, 0xFFFFFFFF);
            unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
            SetColor(3, 5, color);
        } else if (timer >= 90) {
            state = HUD_FINISH;
            timer = 0;
        }
    }
}

inline void HudResSet::Update() {
    switch (state) {
    case HUD_OPEN:
        if (timer <= 15) {
            HudTail_SetScale(this, 1.0f, timer / 15.0f);
        } else if (timer >= 45) {
            state = HUD_TEXT_IN;
            timer = 0;
        }
        break;
    case HUD_TEXT_IN:
        if (timer <= 20) {
            int a = (int)(255.0f * (timer / 20.0f));
            unsigned int color = HudColor_SetAlpha(0xFFFFFF00u, a);
            for (int i = 0; i < 3; i++) {
                texts[i].color = HudColor_SetAlpha((int)0xFFFFFF00, a);
            }
            res[0].SetColor(color);
        } else if (timer >= 80) {
            state = HUD_EXTRA;
            timer = 0;
            if (skipCheck == 0) {
                state = HUD_RESULT;
            }
        }
        break;
    case HUD_EXTRA:
        AnimExtra();
        break;
    case HUD_RESULT:
        AnimResult();
        break;
    case HUD_FINISH: {
        clInputInterface *in = InputMgr_GetPlayer(GetInputManager(), 0);
        if (!(in->GetAccelerator() >= 0.7f)) {
            in->IsPressed(0x2000);
        }
        state = HUD_DONE;
        timer = 0;
        break;
    }
    case HUD_DONE:
        return;
    }
    timer++;
}

void clCSResultChallenge::TickHud() {
    this->step.p->Update();
    if (this->step.p->state == HudResState::HUD_DONE) {
        this->t = 0.0f;
        this->state = STATE_EXIT_WAIT;
    }
}

/* Views of the HudResSet sub-objects touched by the intro steps. */

extern "C" void clCSResultChallenge_Load(void) {
    PreloadResource(0x16D8);
    PreloadResource(0x14BA);
    PreloadResource(0x16D1);
    PreloadResource(0x16D2);
    TextManager tm;
    tm.font = 1;
    tm.SetTexture(GetLangText(0x8A, -1));
    TexMgr_Apply(&tm);
    int idx = g_cupId - 8;
    if (idx != 9 && idx != 6) {
        tm.SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].before, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].after, -1));
        TexMgr_Apply(&tm);
    }
}

static void Record_WaitIntro(clCSResultChallenge *self) {
    if (self->t >= 160.0f) {
        self->state = clCSResultChallenge::STATE_RECORD;
        self->t = 0.0f;
    }
}

static void Record_WaitExit(clCSResultChallenge *self) {
    if (self->t >= 180.0f) {
        self->t = 0.0f;
        self->state = clCSResultChallenge::STATE_DONE;
    }
}

static void Record_SpawnSpark(clCSResultChallenge *self) {
    int i;
    for (i = 0; i < 5; i++) {
        if (self->sparks[i].life < 0) {
            float ang = rand() % 360;
            self->sparks[i].x = 90.0f * LUTTrig_SinDeg(ang) + self->cx;
            self->sparks[i].y = 90.0f * LUTTrig_CosDeg(ang) + self->cy;
            self->sparks[i].life = 0;
            return;
        }
    }
}
