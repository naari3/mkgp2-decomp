/*
 * clCSSceneAccoladeTA: the time attack result scene (lap time, rank, record
 * name entry, then the coin continue panel).
 *
 * `-inline deferred,noauto`: the definitions are in reverse address order.
 * In the original `.data` the scene's base list and table come before the
 * jump table of Update, and the RTTI names in `.rodata` are clCSSceneGetTitle,
 * clSceneInterface (the dynamic_cast in the constructor, made while
 * parsing), then clCSSceneAccoladeTA (the class action at the end of the
 * file, before any deferred code is generated), then the code's literals in
 * generation order. The literals no code of this unit seems to use belong to
 * the name entry of game/flowcard/name_entry.hpp, which clFlowCard.cpp
 * shares: its weak copies made here are dropped by the linker.
 *
 * CoinContinue's members are inline functions of game/CoinContinueInline.h
 * and RecordBanner::Update is inline in this file; with `-sym on` each is
 * generated right behind its first user, as in the target's exception
 * table, and none is expanded because the yes/no panel's inline functions
 * (game/ChoicePanelInline.h) put their estimates above the inline limit
 * (docs/thread_tips.md, "Why a header function is generated behind its
 * user and not expanded"). The copies of the panel's functions made here
 * are dropped by the linker. FadeTrack's inline constructor (0x8021ED0C)
 * is emitted after them as in the target.
 */
/* The head of .rodata: tables of shared headers, in this order. Nothing here
 * reads them; the name entry's come with clCSSceneAccoladeTA_types.h. */
#include "game/speed_curves.h"
#include "game/shared_param_table.h"
static const float sZeroVec[3] = { 0.0f, 0.0f, 0.0f };
#include "game/ItemDisplay.h"
#include "game/GameIds.h"
#include <vector>
/* The panel as the class it is: std::vector lists, owning sprite slots and
 * the inline functions of game/ChoicePanelInline.h. */
#define CHOICEPANEL_INLINE
struct Sprite;
struct TextManager;
#define RESULTSCENE_INLINE_SPRITE_HOLDER
#include "game/types/SpriteHolder.h"
#define CHOICEPANEL_PART SpriteHolder
#include "game/clCSSceneAccoladeTA_types.h"
#include "game/ChoicePanelInline.h"

void DrawResultSprite(int layer, float x, float y, float alpha, int resource, int flags);
/* Shared tables nothing here reads. */
#include "game/popup_tables.h"
/* The cup and course title sprites, the values of CSPartsResultStage.cpp's
 * kStageCupSprites and kStageCourseSprites (normal cups, challenge cups). */
static const int sCupTitleRes[8] = { 0x16EE, 0x16F0, 0x1705, 0x1706, 0x1707, 0x1708, 0x16ED, 0x16EF };
static const int sCourseTitleRes[2][8][2] = {
    { { 0x1A7A, 0x1A7B }, { 0x1A7E, 0x1A7F }, { 0x1A80, 0x1A81 }, { 0x1A82, 0x1A83 },
      { 0x1A84, 0x1A85 }, { 0x1A86, 0x1A87 }, { 0x1A78, 0x1A79 }, { 0x1A7C, 0x1A7D } },
    { { 0x1A7A, 0x1A7B }, { 0x1A7E, 0x1A7F }, { 0x1A80, 0x1A81 }, { 0x1A82, 0x1A83 },
      { 0x1A84, 0x1A85 }, { 0x1A86, 0x1A87 }, { 0x1A78, 0x1A79 }, { 0x1A7C, 0x1A7D } }
};
static const float s_partX[9] = { 165.0f, 206.0f, 243.0f, 274.0f, 315.0f, 361.0f, 399.0f, 440.0f, 483.0f };
static const short s_courseRes[8][2] = { { 0x1AB6, 0x1AB7 }, { 0x1ABA, 0x1ABB }, { 0x1AC4, 0x1AC5 }, { 0x1AC6, 0x1AC7 }, { 0x1AC8, 0x1AC9 }, { 0x1ACA, 0x1ACB }, { 0x1AB4, 0x1AB5 }, { 0x1AB8, 0x1AB9 } };
static const float s_rowY[3] = { 244.0f, 278.0f, 312.0f };
/* The lap and value columns, by isEnglishVersion(). */
static const float kLapX[2] = { 76.0f, 52.0f };
static const float kValueX[2] = { 384.0f, 432.0f };

TaEntry g_taRaceRecord; /* the time attack run just finished */

static inline int TA_isReverse() { return g_reverseRoundFlag == 1 ? 1 : 0; }
/* The digit loop is an inline in the original: only then is the strength-
 * reduced offset counter initialised with `mr` from `i` (regalloc_patterns 94).
 * `res` is the caller's local (reference parameter), so it is coloured after
 * the inline temps. */
static inline void TA_makeDigits(clCSSceneAccoladeTA *self, int &res) {
    for (int i = 0; i < 9; i++) {
        res = Time_GetClockDigit(8 - i, self->time) + 0x1531;
        self->digits[i] = new clCSPartsResultTimeNum(res);
        self->digits[i]->obj = 1;
        self->digits[i]->Start();
    }
}

static inline void StripNameSpaces(unsigned short *buf) {
    for (int i = 0; i < 5; buf++, i++) {
        if (*buf == 0x8162) {
            *buf = 0;
        }
    }
}

static inline int TA_rev() { return g_reverseRoundFlag; }
static inline int TA_lng() { return g_longRoundFlag; }
static inline int TA_cup() { return g_cupId; }
static inline int TA_cc() { return g_ccClass; }
static inline int TA_kart() { return g_kartVariant; }
static inline int TA_chara() { return g_characterId; }

#include "game/CoinContinueInline.h"
extern "C" clSceneInterface *clCSSceneAccoladeTA_Create(void) {
    return new clCSSceneAccoladeTA;
}
void clCSSceneAccoladeTA::Destroy() {
    delete this;
}
void clCSSceneAccoladeTA::DrawResult(float alpha) {
    float k;
    float pulse = 1.0f - LUT_Sin12Bit(3.0f * x14);
    Draw2D_SpriteScaledAlpha(1, 320.0f, 154.0f, 1.25f, 1.0f, alpha, 0x152F, 0);
    DrawResultSprite(1, 254.0f, 32.0f, alpha, s_courseRes[g_cupId - 1][g_longRoundFlag], 0);
    DrawResultSprite(1, 173.0f, 132.0f, alpha, 0x1530, 0);
    for (int i = 0; i < 9; i++) {
        if (0.0f == k) {
            digits[i]->Start();
        }
        digits[i]->SetPos(s_partX[i], 177.0f);
        digits[i]->alpha = alpha;
        digits[i]->Update();
        digits[i]->Draw();
    }
    Draw2D_SpriteScaledAlpha(1, 320.0f, 102.0f, 1.25f, 1.0f, alpha, 0x1540, 1);
    Draw2D_SpriteScaledAlpha(1, 320.0f, 207.0f, 1.25f, 1.0f, alpha, 0x1540, 1);
    const float *lx = &kLapX[isEnglishVersion()];
    const float *vx = &kValueX[isEnglishVersion()];
    if (rank >= 0) {
        if (rank < 10) {
            Draw2D_TextF1RGBA(1, *lx, s_rowY[0], 1.0f, pulse, pulse,
                        alpha,
                        (const char *)GetTextureByIdAndLang(0x3A, -1));
            Draw2D_TextF1RGBA(1, *vx, s_rowY[0], 1.0f, pulse, pulse,
                        alpha,
                        (const char *)GetTextureByIdAndLang(0x3B, -1), rank + 1);
        } else {
            Draw2D_TextF1RGBA(1, *lx, s_rowY[0], 1.0f, 1.0f, 1.0f,
                        alpha,
                        (const char *)GetTextureByIdAndLang(0x3A, -1));
            Draw2D_TextF1RGBA(1, *vx, s_rowY[0], 1.0f, 1.0f, 1.0f,
                        alpha,
                        (const char *)GetTextureByIdAndLang(0x3B, -1), rank + 1);
        }
    }
    if (time < best || best < 0.0f) {
        Draw2D_TextF1RGBA(1, *lx, s_rowY[1], 1.0f, pulse, pulse,
                    alpha,
                    (const char *)(GetTextureByIdAndLang(0x40, -1)));
        Draw2D_TimeRGBA(1, 0, *vx, s_rowY[1], 1.0f, pulse, pulse, alpha, time);
    } else {
        Draw2D_TextF1RGBA(1, *lx, s_rowY[1], 1.0f, 1.0f, 1.0f,
                    alpha,
                    (const char *)(GetTextureByIdAndLang(0x40, -1)));
        Draw2D_TimeRGBA(1, 0, *vx, s_rowY[1], 1.0f, 1.0f, 1.0f, alpha, best);
    }
    if (g_ccClass != CCCLASS_50) {
        Saturate_Double((x10 - 125.0f) / 25.0f, 0.0f, 1.0f);
        if (rank == 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, pulse,
                            pulse, alpha, (const char *)(GetTextureByIdAndLang(0x3C, -1)));
            } else {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, pulse,
                            pulse, alpha, (const char *)(GetTextureByIdAndLang(0x3C, -1)));
            }
            Draw2D_TimeRGBA(1, 0, *vx, s_rowY[2], 1.0f, pulse, pulse, alpha,
                        TaRecord_GetTime_Current(0));
        } else {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, 1.0f,
                            1.0f, alpha, (const char *)(GetTextureByIdAndLang(0x3C, -1)));
            } else {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, 1.0f,
                            1.0f, alpha, (const char *)(GetTextureByIdAndLang(0x3C, -1)));
            }
            Draw2D_TimeRGBA(1, 0, *vx, s_rowY[2], 1.0f, 1.0f, 1.0f, alpha,
                        TaRecord_GetTime_Current(0));
        }
    }
    if (rank == 0) {
        DrawResultSprite(1, 298.0f, 363.0f, alpha, 0x153D, 0);
        DrawResultSprite(1, 504.0f, 363.0f, alpha, 0x153E, 0);
        DrawResultSprite(1, 320.0f, 362.0f, alpha, 0x153F, 0);
    }
}
RecordBanner::RecordBanner() : flash(new Sprite(0x49, 1, 0)), glow(0), label(0), state(0), timer(0), done(0) {

    rows[0].SetPos(290.0f, 178.0f);
    rows[1].SetPos(290.0f, 209.0f);
    if (isEnglishVersion() == 1) {
        TextRow_AddText(&rows[0], "Staff ghost car", 0xE0, 0x20, 0x20, -2.0f);
        TextRow_AddText(&rows[1], "is available !", 0xFF, 0xFF, 0xFF, -2.0f);
    } else {
        TextRow_AddText(&rows[0], "スタッフゴースト", 0xE0, 0x20, 0x20, -2.0f);
        TextRow_AddText(&rows[0], "が出現", 0xFF, 0xFF, 0xFF, -2.0f);
        TextRow_AddText(&rows[1], "するようになりました！", 0xFF, 0xFF, 0xFF, -2.0f);
    }
    for (int i = 0; i < 2; i++) {
        rows[i].SetVisible(1);
        rows[i].SetLayer(6);
        TextRow_SetAlpha(&rows[i], 0);
        TextRow_Layout(&rows[i]);
    }
    flash->SetPos(320.0f, 230.0f);
    flash->layer = 5;
    ResCtrl rc;
    rc.resId = 0x192A;
    rc.Show(320.0f, 230.0f, 1.0f);
    label = new SpriteBox(&rc, 6);
    label->SetActive(0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x1D08;
    rc.Show(190.0f, 228.0f, 1.0f);
    glow = new SpriteBox(&rc, 6);
    glow->SetActive(0);
    ResCtrl_Clear(&rc);
    rc.mode = 2;
    rc.SetSize(640.0f, 480.0f);
    rc.Show(320.0f, 240.0f, 1.0f);
    rc.SetColor(0);
    back = new SpriteBox(&rc, 5);
}
inline void RecordBanner::Update() {
    InputState *in = GetInput();
    switch (state) {
    case 0: {
        int a = 128.0f * (timer / 6.0f);
        if (a >= 128) {
            a = 128;
        }
        back->SetAlpha(a);
        if (!(flash.get())->IsPlaying()) {
            state++;
            glow->SetActive(1);
            label->SetActive(1);
            timer = 0;
            back->SetAlpha(128);
        }
        break;
    }
    case 1:
        if (timer <= 10) {
            int a = 255.0f * (timer / 10.0f);
            TextRow_SetAlpha(&rows[0], a);
            TextRow_SetAlpha(&rows[1], a);
        }
        if (in->held == 1 || timer >= 240) {
            state++;
            timer = 0;
            glow->SetActive(0);
            label->SetActive(0);
            (flash.get())->SetupAnim(0x48, 1, 0);
        }
        break;
    case 2: {
        if (timer <= 10) {
            int a = 255.0f * (1.0f - timer / 10.0f);
            TextRow_SetAlpha(&rows[0], a);
            TextRow_SetAlpha(&rows[1], a);
        }
        int a = 128.0f * (1.0f - timer / 6.0f);
        if (a < 0) {
            a = 0;
        }
        back->SetAlpha(a);
        if (!(flash.get())->IsPlaying()) {
            state++;
            timer = 0;
            done = 1;
        }
        break;
    }
    case 3:
        return;
    }
    label->Cull();
    glow->Cull();
    back->Cull();
    (flash.get())->AdvanceAnim(0.0165f);
    timer++;
}

void clCSSceneAccoladeTA::Update() {
    if (done) {
        return;
    }
    unsigned char pressed = 0;
    if (state == STATE_DONE) {
        done = 1;
        return;
    }
    if (GetInput()->held == 1) {
        SetRumbleMode(0, 1, 1);
        pressed = 1;
    }
    switch (state) {
    case STATE_FADE_IN:
        fade = 1.0f - timer / 40.0f;
        if (timer >= 40.0f) {
            timer = 0.0f;
            state = STATE_RESULT_IN;
            SetRumbleOutput(0, 1);
            if (g_reverseRoundFlag == 1) {
                blink.p->Open();
            }
        }
        break;
    case STATE_RESULT_IN:
        DrawResult(timer / 40.0f);
        if (timer >= 40.0f) {
            timer = 0.0f;
            state = STATE_RESULT;
            prompt.p->FadeIn();
        }
        break;
    case STATE_RESULT:
        DrawResult(1.0f);
        if (timer >= 300.0f || pressed) {
            prompt.p->FadeOut();
            timer = 0.0f;
            if (showBanner == 1) {
                state = STATE_BANNER_IN;
            } else {
                state = STATE_RESULT_OUT;
            }
            if (g_reverseRoundFlag == 1) {
                blink.p->Close();
            }
        }
        break;
    case STATE_RESULT_OUT:
        DrawResult(1.0f - timer / 40.0f);
        if (timer >= 40.0f) {
            timer = 0.0f;
            if (rank >= 0 && rank < 10) {
                if (noRecord == 1) {
                    state = STATE_RECORD_IN;
                } else {
                    state = STATE_NAME_ENTRY_START;
                }
            } else {
                state = STATE_FADE_OUT;
            }
        }
        break;
    case STATE_BANNER_IN:
        if (banner == 0) {
            banner = new RecordBanner;
        }
        DrawResult(1.0f);
        if (timer >= 40.0f) {
            timer = 0.0f;
            state = STATE_BANNER;
        }
        break;
    case STATE_BANNER:
        DrawResult(1.0f);
        if (banner->done) {
            timer = 0.0f;
            state = STATE_BANNER_OUT;
        }
        break;
    case STATE_BANNER_OUT:
        DrawResult(1.0f);
        if (timer >= 40.0f) {
            timer = 0.0f;
            if (banner != 0) {
                delete banner;
                banner = 0;
            }
            if (rank >= 0 && rank < 10) {
                if (noRecord == 0) {
                    state = STATE_NAME_ENTRY_START;
                } else {
                    state = STATE_RECORD_IN;
                }
            } else {
                state = STATE_FADE_OUT;
            }
        }
        break;
    case STATE_NAME_ENTRY_START:
        entry = new NameEntry(IsAsciiKeyboard());
        ItemDisplay_GetOrCreate()->Start(0x1AD8);
        state = STATE_NAME_ENTRY;
        break;
    case STATE_NAME_ENTRY:
        entry->Update();
        if (entry->IsDone() == 1) {
            unsigned short buf[5];
            CopyCardWide(buf, entry->name.c + 1, 5);
            unsigned short *p = buf;
            StripNameSpaces(p);
            name.c[0] = *p;
            name.c[1] = buf[1];
            name.c[2] = buf[2];
            name.c[3] = buf[3];
            name.c[4] = buf[4];
            delete entry;
            entry = 0;
            ItemDisplay_GetOrCreate()->Hide();
            RecName *rec = TaRecord_GetEntry_Current(rank);
            rec->c[0] = name.c[0];
            rec->c[1] = name.c[1];
            rec->c[2] = name.c[2];
            rec->c[3] = name.c[3];
            rec->c[4] = name.c[4];
            rec->c[5] = name.c[5];
            SetInput(1);
            state = STATE_NAME_ENTERED;
            timer = 0.0f;
        }
        break;
    case STATE_NAME_ENTERED:
        timer = 0.0f;
        state = STATE_RECORD_IN;
        break;
    case STATE_RECORD_IN:
        record->Show();
        timer = 0.0f;
        state = STATE_RECORD;
        break;
    case STATE_RECORD:
        record->Update();
        if (timer >= 600.0f || (timer >= 45.0f && pressed)) {
            record->Close();
            timer = 0.0f;
            state = STATE_RECORD_OUT;
        }
        break;
    case STATE_RECORD_OUT:
        record->Update();
        if (record->done == 1) {
            state = STATE_FADE_OUT;
            timer = 0.0f;
        }
        break;
    case STATE_FADE_OUT:
        fade = timer / 30.0f;
        if (timer >= 30.0f) {
            timer = 0.0f;
            fade = 1.0f;
            state = STATE_COURSE_RESET;
        }
        break;
    case STATE_COURSE_RESET:
        course.p->alpha = 0.0f;
        timer = 0.0f;
        state = STATE_REVEAL;
        if (has_title_changed() == 1 || noRecord != 0) {
            state = STATE_REVEAL;
        } else {
            state = STATE_FINISH;
        }
        g_flashFx->Show();
        break;
    case STATE_REVEAL:
        fade = 1.0f - timer / 40.0f;
        if (timer >= 40.0f) {
            timer = 0.0f;
            fade = 0.0f;
            if (has_title_changed() == 1) {
                state = STATE_TITLE_IN;
            } else if (noRecord != 0) {
                state = STATE_COIN_IN;
            } else {
                state = STATE_FINISH;
            }
        }
        break;
    case STATE_TITLE_IN:
        if (timer <= 1.0f) {
            SetRumbleOutput(0, 0);
        }
        title->Update();
        if (timer >= 30.0f) {
            state = STATE_TITLE;
            timer = 0.0f;
        }
        break;
    case STATE_TITLE:
        title->Update();
        if (title->done == 1) {
            state = STATE_TITLE_OUT;
            timer = 0.0f;
            SetRumbleOutput(0, 1);
        }
        break;
    case STATE_TITLE_OUT:
        title->Update();
        if (timer >= 30.0f) {
            if (noRecord != 0) {
                state = STATE_COIN_IN;
            } else {
                state = STATE_FINISH;
            }
            timer = 0.0f;
            fade = 1.0f;
            g_flashFx->Show();
        }
        break;
    case STATE_COIN_IN:
        if (coin == 0) {
            TaPassword_Clear();
            /* inline getters: these six are coloured before the loop temps
             * (regalloc_patterns 89) */
            int rev = TA_rev();
            int lng = TA_lng();
            int cup = TA_cup();
            int cc = TA_cc();
            int kart = TA_kart();
            int chara = TA_chara();
            TaPassword_Build(&g_playerData, chara, kart, cc, cup, lng, rev, GetCoinMilage(&g_playerData) + GetEarnedCoins(),
                        g_playerData.title, g_playerData.titleParam, g_playerData.titleName, 1, g_totalRaceTime);
            DebugPrintf("password : %s\n", TaPassword_GetText());
            coin = new CoinContinue;
        }
        if (fade > 0.0f) {
            fade = 1.0f - timer / 30.0f;
        }
        coin->Update();
        if (timer >= 30.0f) {
            state = STATE_COIN;
            timer = 0.0f;
        }
        break;
    case STATE_COIN:
        coin->Update();
        if (coin->state == 3) {
            state = STATE_COIN_OUT;
            timer = 0.0f;
        }
        break;
    case STATE_COIN_OUT:
        fade = timer / 30.0f;
        if (timer >= 30.0f) {
            state = STATE_FINISH;
            timer = 0.0f;
        }
        break;
    case STATE_FINISH:
        SetRumbleOutput(0, 0);
        g_flashFx->Hide();
        state = STATE_DONE;
        break;
    }
    if (banner != 0) {
        banner->Update();
    }
    timer += 1.0f;
    course.p->AdvanceAnim(0.0165f);
    SpritePairOwner_Tick(prompt.p);
    RumbleUpdate();
    Blink *b = blink.p;
    if (b->active) {
        if (b->t <= 8) {
            float a = b->closing == 0 ? b->t / 8.0f
                                      : 1.0f - b->t / 8.0f;
            b->spr->alpha = a;
            if (b->t++ == 8 && b->closing) {
                b->active = 0;
                b->closing = 0;
            }
        }
        b->spr->AdvanceAnim(0.0165f);
    }
}
void clCSSceneAccoladeTA::Draw() {
    {
        ResCtrl bg;
        unsigned int c = 255.0f * fade;
        bg.mode = 2;
        bg.SetSize(640.0f, 480.0f);
        bg.Show(320.0f, 240.0f, 1.0f);
        bg.SetColor(c);
        SpriteHandle_DrawOnce(&bg, 7);
    }
    if (done != 1) {
        course.p->Draw();
        {
            ResCtrl band;
            unsigned int c2 = Color_PackRGBA(0x3C, 0x28, 0x0A, (int)(64.0f * course.p->alpha));
            band.mode = 2;
            band.SetSize(640.0f, 480.0f);
            band.Show(320.0f, 240.0f, 1.0f);
            band.SetColor(c2);
            SpriteHandle_DrawOnce(&band, 0);
        }
        prompt.p->Draw();
        if (banner != 0) {
            banner->Draw();
        }
        if (state >= STATE_TITLE_IN && state <= STATE_TITLE_OUT) {
            title->Draw();
        }
        if (state >= STATE_COIN_IN && state <= STATE_COIN_OUT && coin != 0) {
            coin->Draw();
        }
        if (entry != 0) {
            entry->Draw();
        }
        if (state >= STATE_RECORD_IN && state <= STATE_RECORD_OUT) {
            record->Draw();
        }
        Blink *b = blink.p;
        if (b->active) {
            b->spr->Draw();
        }
        HSD_StateInvalidate(-1);
    }
}
clCSSceneAccoladeTA::clCSSceneAccoladeTA()
    : state(STATE_FADE_IN), timer(0.0f), x18(0), noRecord(0), rank(-1), showBanner(0), time(0.0f), best(-1.0f), fade(1.0f),
      credit(0), record(0), banner(0), title(0), coin(0), entry(0), prompt(new SpritePairOwner(0x74, -1, 0x1872, -1, 4)),
      course(new Sprite(0x14F, 0, 0)), blink(new Blink) {
    rank = TaRecord_GetLastInsertedRank();
    noRecord = Card_IsCardInReader();
    showBanner = RoundResult_GetInstance()->firstClear;
    time = g_totalRaceTime;
    for (int k = 0; k < 6; k++) name.c[k] = 0;
    best = time;
    g_taRaceRecord.Set(g_kartVariant, g_characterId, g_ccClass, TA_isReverse(), g_longRoundFlag, g_cupId, 1000.0f * g_totalRaceTime);
    if (TaPassword_GetText() != 0) {
        DebugPrintf("%s\n", TaPassword_GetText());
        unsigned short buf[5];
        TaPassword_GetName(buf);
        for (int i = 0; i < 5; i++) {
            DebugPrintf("name%d :%d \n", i, buf[i]);
        }
        DebugPrintf("chara :%d \n", TaPassword_GetChara());
        DebugPrintf("class :%d \n", TaPassword_GetClass());
        DebugPrintf("stage :%d \n", TaPassword_GetStage());
        DebugPrintf("type  :%d \n", TaPassword_GetType());
        DebugPrintf("dir   :%d \n", TaPassword_GetDir());
        DebugPrintf("record:%f \n", TaPassword_GetRecord());
    }
    if (noRecord == 0) {
        /* fakematch (cast): the run is stored over PlayerData raceTime..kart as
         * one TaEntry copy.
         * natural: a TA record struct inside PlayerData (g_playerData.ta =
         * g_taRaceRecord). 12-27, lane 2: with the record nested, RankLog's
         * whole-PlayerData copy (g_playerDataAtRaceStart = g_playerData) comes
         * out 8 instructions shorter; storing the seven fields one by one
         * changes this unit's code. */
        *(TaEntry *)&g_playerData.raceTime = g_taRaceRecord;
    }
    int res;
    TA_makeDigits(this, res);
    record = new clCSPartsTARanking;
    record->obj = 1;
    record->Start();
    title = dynamic_cast<clCSSceneGetTitle *>(clCSSceneGetTitle_Create());
    showBanner = RoundResult_GetInstance()->firstClear;
    SpritePairOwner_Reset(prompt.p);
    prompt.p->SetFrontPos(286.0f, 454.0f);
    prompt.p->SetFrontHandlePos(345.0f, 450.0f);
    entry = 0;
    course.p->layer = 0;
    course.p->SetPos(320.0f, 240.0f);
    SetCourseAnim(course.p, 0xA9C, 0);
    SetCourseAnim(course.p, 0xA9D, 1);
    course.p->Preload();
    course.p->alpha = 1.0f;
    blink.p->spr->layer = 5;
    blink.p->spr->x = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
    blink.p->spr->y = 32.0f;
    SetInput(1);
}
clCSSceneAccoladeTA::~clCSSceneAccoladeTA() {
    for (int i = 0; i < 9; i++) {
        if (digits[i] != 0) {
            delete digits[i];
            digits[i] = 0;
        }
    }
    if (credit != 0) {
        delete credit;
        credit = 0;
    }
    if (record != 0) {
        delete record;
        record = 0;
    }
    if (banner != 0) {
        delete banner;
        banner = 0;
    }
    if (entry) {
        NameEntry *e = entry;
        delete e;
    }
    if (title != 0) {
        title->Destroy();
    }
    if (coin != 0) {
        delete coin;
    }
}
