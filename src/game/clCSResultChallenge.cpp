
/*
 * 0x801477BC..0x801493B0: clCSResultChallenge, the challenge-mode result
 * panel (score, record digits and the cup labels), with the record panel's
 * sprite set (HudResSet) and the ResTrio holder it draws with.
 */

#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/types/Vec.h"
#include "game/InputButtons.h"
#include "game/Clamp.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"

#include "game/types/clYTaskInterface.h"

#include "game/GetLangText.h"
#include "game/SpriteHandle.h"
#include "game/TextRenderer_Draw.h"
#include "game/clGame.h"
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/LUT_Trig.h"
#include "game/CoinMilage.h"
#include "game/Debug.h"
#include "game/clCSResultChallenge.h"
#include "game/types/TextManager.h"
#include "game/types/HudResSet.h"
#include "game/types/clInputInterface.h"
#include "game/types/clCSModel.h"
#include "game/types/ConfettiField.h"
#include "game/clCpop.h"
#include "game/BootDispatcher.h"
#include <stdlib.h>
#include <string.h>
#include "game/types/ResCtrl.h"
#include "game/types/ResTrio.h"
#include "game/unused_zero.h"
#include "game/KeepWithin.h"

struct HudResSet;

/* The record panel's sprite set, as real classes: the constructor
 * (the HudResSet constructor) builds the member arrays itself and its exception table
 * names their destructors (game/types/HudResSet.h). */

/* The same as ResCtrl::SetColor, written as a loop (it compiles differently). */
inline void ResCtrl::FillColors(unsigned int c) {
    for (int i = 0; i < 4; i++) {
        colors[i] = c;
    }
}

/* ResTrio's destructor is this file's: its copy lies at the end of the main
 * .text, behind the HudResSet constructor that needs it. */
inline ResTrio::~ResTrio() {}

static clCTaskInterface *CreateCpopSuccess(int layer) {
    return new clCpopSuccess(layer, 0);
}

static clCTaskInterface *CreateCpopFail(int layer) {
    return new clCpopFail(layer, 0);
}

/* The text ids shown before and after the score (GetLangText). */
struct ScoreTextIds {
    int before;
    int after;
};

/* .rodata 0x80362778..0x80362858 (record HUD). */
static const Vec sRecordModelPos = {0.0f, 0.0f, -5.0f};
extern const ScoreTextIds g_challengeScoreTextIds[8] = {
    {0, 0},
    {LANG_SCORE_DEFEATED, LANG_UNIT_CREATURES},
    {LANG_SCORE_TIME_LEFT, LANG_UNIT_SECONDS},
    {LANG_SCORE_TIME_LEFT, LANG_UNIT_SECONDS},
    {LANG_SCORE_PILLARS, LANG_UNIT_OF_4_PILLARS},
    {0, 0},
    {LANG_SCORE_TOTAL_COINS, LANG_UNIT_COINS},
    {LANG_SCORE_DISTANCE, LANG_UNIT_METERS},
};
static const short sRecordDigitTex[10] = {
    RES_SYSFONT_24_DIGIT_0, RES_SYSFONT_24_DIGIT_0 + 2, RES_SYSFONT_24_DIGIT_0 + 4,
    RES_SYSFONT_24_DIGIT_0 + 6, RES_SYSFONT_24_DIGIT_0 + 8, RES_SYSFONT_24_DIGIT_0 + 10,
    RES_SYSFONT_24_DIGIT_0 + 12, RES_SYSFONT_24_DIGIT_0 + 14, RES_SYSFONT_24_DIGIT_0 + 16,
    RES_SYSFONT_24_DIGIT_0 + 18
};

/* The unit defers code generation (-inline deferred, -sym on): the functions
 * are written highest address first. clCSResultChallenge's table, record and
 * names are written first, with its inline Finish, in front of every
 * function and string literal; the functions of the included files (Finish,
 * TextManager's constructor, the destructors of the std::auto_ptr members) get .text sections of their own behind the main file's, in the
 * order their bodies are first read. */

static unsigned int HudColor_SetAlpha(unsigned int c, unsigned char a) {
    return (c & ~0xFF) | a;
}

static int HudColor_SetAlpha(int c, unsigned char a) {
    return (c & ~0xFF) | a;
}

inline void HudResSet::SetTailScale(float sx, float sy) {
    for (int i = 0; i < 3; i++) {
        tail.res[i].SetScaleXY(sx, sy);
    }
}

inline void ResTrio::Draw(int layer) {
    res[0].DrawOnce(layer);
    res[1].DrawOnce(layer);
    res[2].DrawOnce(layer);
}

/* The panel's tail, its three texts and eleven sprites, once. */
inline void HudResSet::Draw() {
    int i;
    TextRenderer *ctx = TextRenderer::GetInstance();
    tail.Draw(layer);
    for (i = 0; i < 3; i++) {
        ctx->Draw(&texts[i], layer);
    }
    for (i = 0; i < 11; i++) {
        res[i].DrawOnce(layer);
    }
}

static inline void ShowDigit(ResCtrl &digit, ResCtrl &flash, short v, float x) {
    digit.resId = v;
    digit.Show(x, 375.0f);
    flash.resId = v;
    flash.Show(x, 375.0f);
    flash.mode = RESCTRL_TEV_TINT;
}

/* ASSUMED function boundaries: the steps of Update. The float pool starts
 * with 90 and the int-to-float constant (clCSResultChallenge::SpawnRecordSpark), then 180, 0
 * (clCSResultChallenge::WaitRecordExit) and 160 (clCSResultChallenge::WaitRecordIntro), in front of the HudManager
 * functions' literals; the rise's 60 200 550 30 70 108 0.75 138 stand
 * between HudResSet::AnimExtra's and Draw's. -inline deferred
 * compiles the file from the bottom up, so these were ordinary functions at
 * those places, expanded into Update by automatic inlining and dropped by
 * the linker. The names are ours. */

/* The challenge result plate: the coin count in two digits and the score
 * (record) in three, each digit twice, the second copy tinted. */
inline HudResSet::HudResSet(int coins, int score, int ly) : HudResState(ly) {
    int i;
    DebugPrintf("Param : %d, Coin : %d\n", score, coins);
    int idx = g_cupId - 8;
    tail.res[0].resId = RES_MILEAGE_PLATE_LARGE;
    tail.res[1].resId = RES_MILEAGE_PLATE_LARGE_MIDDLE;
    tail.res[2].resId = RES_MILEAGE_PLATE_LARGE_END;
    tail.res[0].Show(156.5f, 360.0f);
    tail.res[1].Show(412.5f, 360.0f);
    tail.res[2].Show(576.0f, 360.0f);
    for (int j = 0; j < 3; j++) {
        tail.res[j].SetScaleXY(1.0f, 0.0f);
    }
    res[0].resId = RES_MILEAGE_COIN;
    res[0].Show(535.0f, 380.0f);
    short v = coins / 10 + RES_COIN_DIGIT_0;
    if (coins / 10 == 0) {
        v = RES_BLANK;
    }
    ShowDigit(res[1], res[3], v, 400.0f);
    v = coins % 10 + RES_COIN_DIGIT_0;
    ShowDigit(res[2], res[4], v, 450.0f);
    /* The record digits go through an int: a short temporary would add a sign
     * extension after each table load, the backend's constant propagation
     * would then run its dead-load pass, and the loop counter's unused
     * "li 0" would be gone before scheduling (docs/regalloc_patterns.md,
     * HudResSet section). */
    int t = sRecordDigitTex[score / 100];
    if (score / 100 == 0) {
        t = RES_BLANK;
    }
    res[5].resId = (short)t;
    res[8].resId = (short)t;
    res[8].mode = RESCTRL_TEV_TINT;
    t = sRecordDigitTex[(score / 10) % 10];
    if (score / 10 == 0) {
        t = RES_BLANK;
    }
    res[6].resId = (short)t;
    res[9].resId = (short)t;
    res[9].mode = RESCTRL_TEV_TINT;
    t = sRecordDigitTex[score % 10];
    res[7].resId = t;
    res[10].resId = t;
    res[10].mode = RESCTRL_TEV_TINT;
    for (i = 0; i < 11; i++) {
        res[i].FillColors(0xFFFFFF00);
    }
    texts[0].SetTexture(GetLangText(LANG_CHALLENGE_COINS));
    texts[0].SetPos(80.0f, 380.0f);
    if (idx == 1 || idx == 6) {
        skipCheck = 0;
        texts[1].SetTexture("");
        texts[2].SetTexture("");
        for (int i = 5; i < 11; i++) {
            res[i].resId = RES_BLANK;
        }
        texts[0].SetPos(80.0f, 360.0f);
        res[1].Show(400.0f, 355.0f);
        res[3].Show(400.0f, 355.0f);
        res[2].Show(450.0f, 355.0f);
        res[4].Show(450.0f, 355.0f);
        res[0].Show(535.0f, 360.0f);
    } else {
        float w = isEnglishVersion() == 0 ? 12.0f : 20.0f;
        skipCheck = 1;
        int len1 = strlen(GetLangText(g_challengeScoreTextIds[idx - 1].before));
        int len2 = strlen(GetLangText(g_challengeScoreTextIds[idx - 1].after));
        int n = 1;
        if (score / 10 > 0) {
            n = 2;
        }
        if (score / 100 > 0) {
            n = 3;
        }
        int m = n;
        if (!isEnglishVersion()) {
            m = n * 2;
        }
        float x0 = 320.0f - 0.5f * (w * (float)(len1 + m + len2 + 1));
        texts[1].SetPos(x0, 330.0f);
        float x = (float)(len1 + 1) * w + x0;
        switch (n) {
        case 3:
            res[5].Show(x, 330.0f);
            res[8].Show(x, 330.0f);
            x += (float)m * w / (float)n;
        case 2:
            res[6].Show(x, 330.0f);
            res[9].Show(x, 330.0f);
            x += (float)m * w / (float)n;
        case 1:
            res[7].Show(x, 330.0f);
            res[10].Show(x, 330.0f);
            x += (float)m * w / (float)n;
        }
        texts[2].SetPos(x, 330.0f);
        texts[1].SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].before));
        texts[2].SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].after));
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

clCSResultChallenge::clCSResultChallenge(int ly, unsigned char act, int score, int id) :
    clCTaskInterface(id), active(act), layer(ly), state(STATE_COUNT), t(0.0f), score(score),
    coinModel(new clCSModel("mario_coin.dat", 0)),
    sparkModel(new clCSModel("k_kira13.dat", 1)), confetti(new ConfettiField), counter(0),
    step(new HudResSet(Clamp<int>(GetChallengeCoins(), 0, 15), score, ly)) {
    glow = 0;
    if (active == 1) {
        counter = CreateCpopSuccess(layer);
    } else {
        counter = CreateCpopFail(layer);
    }
    coinModel->SetScreenScale(0.0f, 1.0f);
    coinModel->SetScale(0.1f, 0.1f, 0.1f);
    coinModel->SetPos(sRecordModelPos.x, sRecordModelPos.y, sRecordModelPos.z);
    sparkModel->SetScreenScale(0.0f, 1.0f);
    sparkModel->SetScale(0.1f, 0.1f, 0.1f);
    sparkModel->SetPos(sRecordModelPos.x, sRecordModelPos.y, sRecordModelPos.z);
    cx = 320.0f;
    cy = 700.0f;
    rot = 0.0f;
    rotSpeed = 0.0f;
    for (int i = 0; i < 5; i++) {
        sparks[i].life = -1;
    }
}

clCSResultChallenge::~clCSResultChallenge() {
    delete confetti;
    counter->Finish();
    CardName_ReleaseTexture();
    ReleaseResource(RES_MILEAGE_COIN);
    ReleaseResource(RES_COIN_DIGIT_0);
    ReleaseResource(RES_MILEAGE_PLATE);
    ReleaseResource(RES_MILEAGE_PLATE_END);
}

/* After the coin count: the record (with an intro on the Bowser castle
 * challenge when active), the record panel, then the wait to leave; no
 * card play goes straight to the wait. Turns the coin, moves the sparks up
 * and runs the confetti. */
void clCSResultChallenge::run() {
    switch (state) {
    case STATE_COUNT:
        if (counter->CanUpdate() == 1) {
            counter->run();
        }
        if (counter->finishState >= 2) {
            t = 0.0f;
            state = STATE_RECORD;
            if (g_cupId == CUP_KP_CHALLENGE && active == 1) {
                state = STATE_INTRO_WAIT;
            }
            if (!IsCardPlayAvailable()) {
                state = STATE_EXIT_WAIT;
            }
        }
        break;
    case STATE_INTRO_WAIT:
        WaitRecordIntro();
        break;
    case STATE_RECORD:
        RiseRecord();
        break;
    case STATE_HUD:
        TickHud();
        break;
    case STATE_EXIT_WAIT:
        WaitRecordExit();
        break;
    case STATE_DONE:
        finishState = 1;
        return;
    }
    rot += rotSpeed;
    if (rot > 360.0f) {
        rot -= 360.0f;
    }
    for (int i = 0; i < 5; i++) {
        if (sparks[i].life >= 0) {
            sparks[i].y += 4.0f;
            if (++sparks[i].life > 10) {
                sparks[i].life = -1;
            }
        }
    }
    if (active == 1) {
        confetti->Update();
    }
    t += 1.0f;
}

/* Draws the glow over the screen, the sprite layer, the coin count, the
 * confetti, the record panel, the turning coin and the sparks. */
void clCSResultChallenge::Draw() {
    ResCtrl rc;
    rc.SetColor(glow);
    rc.FillScreen();
    rc.DrawOnce(layer);
    SpriteHandle_DrawSingleLayer(layer);
    if (state == STATE_COUNT && counter->CanDraw() == 1) {
        counter->Draw();
    }
    if (IsCardPlayAvailable() == 1 && active == 1) {
        confetti->Draw();
    }
    step->Draw();
    coinModel->SetScreenPos(cx, cy);
    coinModel->SetRotationY(MTXDegToRad(rot));
    coinModel->Draw();
    /* The live sparks shrink and fade over their 10 frames. */
    for (int i = 0; i < 5; i++) {
        if (sparks[i].life >= 0) {
            float a = 1.0f - sparks[i].life / 10.0f;
            sparkModel->SetScreenPos(sparks[i].x, sparks[i].y);
            sparkModel->SetAlpha(a);
            float sc = 0.1f * a;
            sparkModel->SetScale(sc, sc, sc);
            sparkModel->Draw();
        }
    }
}

/* The coin rises from below the screen over 60 frames, spinning and
 * throwing sparks, slows its spin, then glows; after 138 frames the record
 * panel opens. */
void clCSResultChallenge::RiseRecord() {
    float t = this->t;
    int frame = (int)t;
    if (t < 60.0f) {
        cy = 550.0f * LUTTrig_CosDeg(90.0f * (t / 60.0f)) + 200.0f;
        rotSpeed = 30.0f;
        if ((frame & 3) == 0) {
            SpawnRecordSpark();
        }
    } else if (t < 70.0f) {
        if ((frame & 3) == 0) {
            SpawnRecordSpark();
        }
    } else if (t < 108.0f) {
        rotSpeed -= 0.75f;
    } else if (t < 138.0f) {
        glow += 3;
    } else {
        this->t = 0.0f;
        state = clCSResultChallenge::STATE_HUD;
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

/* The extra line pops in (20 frames, growing and fading in), its flash fades
 * out from frame 30 to 45, and at 90 the result follows. */
inline void HudResSet::AnimExtra() {
    if (timer < 20) {
        float t = timer / 20.0f;
        int a = (int)(3.0f * (255.0f * t));
        KeepAtMost(a, 255);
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

/* The same for the result line, with its sound; at 90 the panel is finished.
 * */
inline void HudResSet::AnimResult() {
    if (timer == 1) {
        SoundMgr_Play(SE_MARIO_COIN);
    }
    if (timer < 20) {
        float t = timer / 20.0f;
        int a = (int)(3.0f * (255.0f * t));
        KeepAtMost(a, 255);
        SetScale(1, 5, 0.2f * t + 1.1f);
        unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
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

/* The record panel: the tail opens over 15 frames, the texts fade in over
 * 20, then the extra line (when skipCheck is set) and the result; the
 * last step reads the pedal and the item button but does nothing with
 * them. */
inline void HudResSet::Update() {
    switch (state) {
    case HUD_OPEN:
        if (timer <= 15) {
            SetTailScale(1.0f, timer / 15.0f);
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
        clInputInterface *in = GetInputManager()->GetPlayer(0);
        if (!(in->GetAccelerator() >= 0.7f)) {
            in->IsPressed(INPUT_ITEM);  /* result unused */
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

/* Runs the record panel until it is done, then waits to leave. */
void clCSResultChallenge::TickHud() {
    step->Update();
    if (step->state == HudResState::HUD_DONE) {
        t = 0.0f;
        state = STATE_EXIT_WAIT;
    }
}

/* Loads the record panel's sprites and texts ahead. */
void clCSResultChallenge_Load(void) {
    PreloadResource(RES_MILEAGE_COIN);
    PreloadResource(RES_COIN_DIGIT_0);
    PreloadResource(RES_MILEAGE_PLATE);
    PreloadResource(RES_MILEAGE_PLATE_END);
    TextManager tm;
    tm.font = 1;
    tm.SetTexture(GetLangText(LANG_CHALLENGE_COINS));
    TexMgr_Apply(&tm);
    int idx = g_cupId - 8;  /* the challenge, 1 (CUP_MR_CHALLENGE) .. 8 */
    /* Original slip: the record panel leaves out challenges 1 and 6, which
     * have no score text; here it is 9 and 6, so challenge 1 loads text 0
     * (original_bugs.md). */
    if (idx != 9 && idx != 6) {
        tm.SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].before));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetLangText(g_challengeScoreTextIds[idx - 1].after));
        TexMgr_Apply(&tm);
    }
}

void clCSResultChallenge::WaitRecordIntro() {
    if (t >= 160.0f) {
        state = clCSResultChallenge::STATE_RECORD;
        t = 0.0f;
    }
}

void clCSResultChallenge::WaitRecordExit() {
    if (t >= 180.0f) {
        t = 0.0f;
        state = clCSResultChallenge::STATE_DONE;
    }
}

/* Starts a spark at a random point 90 from the coin, in the first free of the
 * five. */
void clCSResultChallenge::SpawnRecordSpark() {
    for (int i = 0; i < 5; i++) {
        if (sparks[i].life < 0) {
            float ang = rand() % 360;
            sparks[i].x = 90.0f * LUTTrig_SinDeg(ang) + cx;
            sparks[i].y = 90.0f * LUTTrig_CosDeg(ang) + cy;
            sparks[i].life = 0;
            return;
        }
    }
}
