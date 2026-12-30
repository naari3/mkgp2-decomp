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
 * CoinContinue's members are inline functions of game/CoinContinueInline.h and
 * RecordBanner::Update is inline in this file; with `-sym on` each is
 * generated right behind its first user, as in the target's exception table,
 * and none is expanded because the yes/no panel's inline functions
 * (game/ChoicePanelInline.h) put their estimates above the inline limit
 * (docs/thread_tips.md, "Why a header function is generated behind its user
 * and not expanded"). The copies of the panel's functions made here are
 * dropped by the linker. FadeTrack's inline constructor is emitted after them
 * as in the target.
 */
/* The head of .rodata: tables of shared headers, in this order. Nothing here
 * reads them; the name entry's come with clCSSceneAccoladeTA_types.h. */
#include "game/SpriteAnimIds.h"
#include "game/clCSSceneAccoladeTA.h"
#include "game/Clamp.h"
#include "game/speed_curves.h"
#include "game/types/ResCtrl.h"
#include "game/shared_param_table.h"
#include "game/unused_zero.h"
#include "game/TitleDisplay.h"
#include "game/GameIds.h"
#include <vector>
#include <memory>
#include "game/clCSSceneAccoladeTA_types.h"
#include "game/ChoicePanelInline.h"
#include "game/misc3d/Draw2D.h"
#include "game/popup_tables.h"
#include "game/SafeDelete.h"
#include "game/RaceSelection.h"
/* The panel as the class it is: std::vector lists, owning sprite slots and
 * the inline functions of game/ChoicePanelInline.h. */
struct Sprite;

/* Shared tables nothing here reads. */
/* The cup and course title sprites, the values of CSPartsResultStage.cpp's
 * kStageCupSprites and kStageCourseSprites (normal cups, challenge cups). */
static const int sCupTitleRes[8] = {
    RES_CUP_LOGO_MR, RES_CUP_LOGO_DK, RES_CUP_LOGO_WC, RES_CUP_LOGO_PC, RES_CUP_LOGO_KP, RES_CUP_LOGO_RB,
    RES_CUP_LOGO_YI, RES_CUP_LOGO_DN
};
static const int sCourseTitleRes[2][8][2] = {
    { { RES_COURSE_LABEL_MR_1, RES_COURSE_LABEL_MR_2 }, { RES_COURSE_LABEL_DK_1, RES_COURSE_LABEL_DK_2 },
      { RES_COURSE_LABEL_WC_1, RES_COURSE_LABEL_WC_2 }, { RES_COURSE_LABEL_PC_1, RES_COURSE_LABEL_PC_2 },
      { RES_COURSE_LABEL_KP_1, RES_COURSE_LABEL_KP_2 }, { RES_COURSE_LABEL_RB_1, RES_COURSE_LABEL_RB_2 },
      { RES_COURSE_LABEL_YI_1, RES_COURSE_LABEL_YI_2 }, { RES_COURSE_LABEL_DN_1, RES_COURSE_LABEL_DN_2} },
    { { RES_COURSE_LABEL_MR_1, RES_COURSE_LABEL_MR_2 }, { RES_COURSE_LABEL_DK_1, RES_COURSE_LABEL_DK_2 },
      { RES_COURSE_LABEL_WC_1, RES_COURSE_LABEL_WC_2 }, { RES_COURSE_LABEL_PC_1, RES_COURSE_LABEL_PC_2 },
      { RES_COURSE_LABEL_KP_1, RES_COURSE_LABEL_KP_2 }, { RES_COURSE_LABEL_RB_1, RES_COURSE_LABEL_RB_2 },
      { RES_COURSE_LABEL_YI_1, RES_COURSE_LABEL_YI_2 }, { RES_COURSE_LABEL_DN_1, RES_COURSE_LABEL_DN_2 } }
};
static const float s_partX[9] = { 165.0f, 206.0f, 243.0f, 274.0f, 315.0f, 361.0f, 399.0f, 440.0f, 483.0f };
#include "game/CourseNameAnims.h"
static const float s_rowY[3] = { 244.0f, 278.0f, 312.0f };
/* The lap and value columns, by isEnglishVersion(). */
static const float kLapX[2] = { 76.0f, 52.0f };
static const float kValueX[2] = { 384.0f, 432.0f };

TaRun g_taRaceRecord; /* the time attack run just finished */

/* The digit loop is an inline in the original: only then is the strength-
 * reduced offset counter initialised with `mr` from `i` (regalloc_patterns 94).
 * `res` is the caller's local (reference parameter), so it is coloured after
 * the inline temps. */
inline void clCSSceneAccoladeTA::MakeDigits(int &res) {
    for (int i = 0; i < 9; i++) {
        res = Time_GetClockDigit(8 - i, time) + 0x1531;
        digits[i] = new clCSPartsResultTimeNum(res);
        digits[i]->obj = 1;
        digits[i]->Start();
    }
}

/* Clears the name entry's empty-place marks (0x8162 '｜') in the five
 * characters. */
static void ClearEmptyMarks(unsigned short *buf) {
    for (int i = 0; i < 5; buf++, i++) {
        if (*buf == 0x8162) {
            *buf = 0;
        }
    }
}

/* The run just finished goes on the card. */
static void StoreTaRun(PlayerData &card, const TaRun &run) {
    card.raceTime = run.time;
    card.cup = run.cup;
    card.longRound = run.longRound;
    card.reverse = run.reverse;
    card.ccClass = run.cc;
    card.character = run.chara;
    card.kart = run.kart;
}
#include "game/CoinContinueInline.h"
clSceneInterface *clCSSceneAccoladeTA_Create(void) { return new clCSSceneAccoladeTA; }
void clCSSceneAccoladeTA::Destroy() { delete this; }
/* The time attack result: course, time, ranking, own record and (above 50cc)
 * the cabinet record, new records pulsing red, and the course record banner
 * for rank 0. Bug: k is never set, so whether the digits restart depends on
 * whatever the register holds (the matched code compares it too). */
void clCSSceneAccoladeTA::DrawResult(float alpha) {
    float k;
    float pulse = 1.0f - LUT_SinDeg(3.0f * x14);
    Draw2D_SpriteScaledAlpha(1, 320.0f, 154.0f, 1.25f, 1.0f, alpha, RES_TA_BAND);
    Draw2D_SpriteAlpha(1, 254.0f, 32.0f, alpha, kCourseNameAnims[g_cupId - 1][g_longRoundFlag]);
    Draw2D_SpriteAlpha(1, 173.0f, 132.0f, alpha, RES_TA_TIME);
    for (int i = 0; i < 9; i++) {
        if (k == 0.0f) {
            digits[i]->Start();
        }
        digits[i]->SetPos(s_partX[i], 177.0f);
        digits[i]->alpha = alpha;
        digits[i]->Update();
        digits[i]->Draw();
    }
    Draw2D_SpriteScaledAlpha(1, 320.0f, 102.0f, 1.25f, 1.0f, alpha, RES_TA_LINE, DRAW2D_ADD);
    Draw2D_SpriteScaledAlpha(1, 320.0f, 207.0f, 1.25f, 1.0f, alpha, RES_TA_LINE, DRAW2D_ADD);
    const float *lx = &kLapX[isEnglishVersion()];
    const float *vx = &kValueX[isEnglishVersion()];
    if (rank >= 0) {
        if (rank < 10) {
            Draw2D_TextF1RGBA(1, *lx, s_rowY[0], 1.0f, pulse, pulse, alpha,
                              GetLangText(LANG_RANKING));
            Draw2D_TextF1RGBA(1, *vx, s_rowY[0], 1.0f, pulse, pulse, alpha,
                              GetLangText(LANG_RANK_OF_50), rank + 1);
        } else {
            Draw2D_TextF1RGBA(1, *lx, s_rowY[0], 1.0f, 1.0f, 1.0f, alpha,
                              GetLangText(LANG_RANKING));
            Draw2D_TextF1RGBA(1, *vx, s_rowY[0], 1.0f, 1.0f, 1.0f, alpha, GetLangText(LANG_RANK_OF_50),
                              rank + 1);
        }
    }
    if (time < best || best < 0.0f) {
        Draw2D_TextF1RGBA(1, *lx, s_rowY[1], 1.0f, pulse, pulse, alpha,
                          GetLangText(LANG_OWN_RECORD));
        Draw2D_TimeRGBA(1, 0, *vx, s_rowY[1], 1.0f, pulse, pulse, alpha, time);
    } else {
        Draw2D_TextF1RGBA(1, *lx, s_rowY[1], 1.0f, 1.0f, 1.0f, alpha, GetLangText(LANG_OWN_RECORD));
        Draw2D_TimeRGBA(1, 0, *vx, s_rowY[1], 1.0f, 1.0f, 1.0f, alpha, best);
    }
    if (g_ccClass != CCCLASS_50) {
        Saturate<float>((x10 - 125.0f) / 25.0f, 0.0f, 1.0f);
        if (rank == 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, pulse, pulse, alpha,
                                  GetLangText(LANG_CABINET_RECORD));
            } else {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, pulse, pulse, alpha,
                                  GetLangText(LANG_CABINET_RECORD));
            }
            Draw2D_TimeRGBA(1, 0, *vx, s_rowY[2], 1.0f, pulse, pulse, alpha, TaRecord_GetTime_Current(0));
        } else {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, 1.0f, 1.0f, alpha,
                                  GetLangText(LANG_CABINET_RECORD));
            } else {
                Draw2D_TextF1RGBA(1, *lx, s_rowY[2], 1.0f, 1.0f, 1.0f, alpha,
                                  GetLangText(LANG_CABINET_RECORD));
            }
            Draw2D_TimeRGBA(1, 0, *vx, s_rowY[2], 1.0f, 1.0f, 1.0f, alpha, TaRecord_GetTime_Current(0));
        }
    }
    if (rank == 0) {
        Draw2D_SpriteAlpha(1, 298.0f, 363.0f, alpha, RES_TA_BANNER);
        Draw2D_SpriteAlpha(1, 504.0f, 363.0f, alpha, RES_TA_BANNER_TIP);
        Draw2D_SpriteAlpha(1, 320.0f, 362.0f, alpha, RES_TA_NEW_COURSE_RECORD);
    }
}

/* The "staff ghost is now available" banner. */
RecordBanner::RecordBanner() : flash(new Sprite(SPR_ANI_GREEN_PLATE02_START)), glow(0), label(0), state(0), timer(0), done(0) {

    rows[0].SetPos(290.0f, 178.0f);
    rows[1].SetPos(290.0f, 209.0f);
    if (isEnglishVersion() == 1) {
        rows[0].AddText("Staff ghost car", 0xE0, 0x20, 0x20, -2.0f);
        rows[1].AddText("is available !", 0xFF, 0xFF, 0xFF, -2.0f);
    } else {
        rows[0].AddText("スタッフゴースト", 0xE0, 0x20, 0x20, -2.0f);
        rows[0].AddText("が出現", 0xFF, 0xFF, 0xFF, -2.0f);
        rows[1].AddText("するようになりました！", 0xFF, 0xFF, 0xFF, -2.0f);
    }
    for (int i = 0; i < 2; i++) {
        rows[i].SetFont(1);
        rows[i].SetLayer(6);
        rows[i].SetAlpha(0);
        rows[i].Layout();
    }
    flash->SetPos(320.0f, 230.0f);
    flash->layer = 5;
    ResCtrl rc;
    rc.resId = RES_PLATE_GREEN;
    rc.Show(320.0f, 230.0f);
    label = new SpriteBox(&rc, 6);
    label->SetActive(0);
    rc.Clear();
    rc.resId = RES_CARD_IMG_01;
    rc.Show(190.0f, 228.0f);
    glow = new SpriteBox(&rc, 6);
    glow->SetActive(0);
    rc.Clear();
    rc.FillScreen();
    rc.SetColor(0);
    back = new SpriteBox(&rc, 5);
}

/* Darkens the screen and opens the banner, shows the text for 240 frames (or
 * until the button), then closes; done is set at the end. */
inline void RecordBanner::Update() {
    clMenuInput *in = GetInput();
    switch (state) {
    case RECORDBANNER_OPENING: {
        int alpha = 128.0f * (timer / 6.0f);
        if (alpha >= 128) {
            alpha = 128;
        }
        back->SetAlpha(alpha);
        if (!flash.get()->IsPlaying()) {
            state++;
            glow->SetActive(1);
            label->SetActive(1);
            timer = 0;
            back->SetAlpha(128);
        }
        break;
    }
    case RECORDBANNER_SHOWN:
        if (timer <= 10) {
            unsigned char alpha = 255.0f * (timer / 10.0f);
            rows[0].SetAlpha(alpha);
            rows[1].SetAlpha(alpha);
        }
        if (in->command == MENUCMD_DECIDE || timer >= 240) {
            state++;
            timer = 0;
            glow->SetActive(0);
            label->SetActive(0);
            flash.get()->SetupAnim(SPR_ANI_GREEN_PLATE02_END);
        }
        break;
    case RECORDBANNER_CLOSING: {
        if (timer <= 10) {
            unsigned char alpha = 255.0f * (1.0f - timer / 10.0f);
            rows[0].SetAlpha(alpha);
            rows[1].SetAlpha(alpha);
        }
        int alpha = 128.0f * (1.0f - timer / 6.0f);
        if (alpha < 0) {
            alpha = 0;
        }
        back->SetAlpha(alpha);
        if (!flash.get()->IsPlaying()) {
            state++;
            timer = 0;
            done = 1;
        }
        break;
    }
    case RECORDBANNER_CLOSED:
        return;
    }
    label->Cull();
    glow->Cull();
    back->Cull();
    flash.get()->AdvanceAnim(0.0165f);
    timer++;
}

/* The result, then the banners earned (staff ghost), the name entry for a
 * course record, the record list, a fade out; after that the next unlock is
 * revealed (title or coins) before the scene finishes. */
void clCSSceneAccoladeTA::Update() {
    if (done) {
        return;
    }
    unsigned char pressed = 0;
    if (state == STATE_DONE) {
        done = 1;
        return;
    }
    if (GetInput()->command == MENUCMD_DECIDE) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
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
                reverseMark->FadeIn();
            }
        }
        break;
    case STATE_RESULT_IN:
        DrawResult(timer / 40.0f);
        if (timer >= 40.0f) {
            timer = 0.0f;
            state = STATE_RESULT;
            prompt->FadeIn();
        }
        break;
    case STATE_RESULT:
        DrawResult(1.0f);
        if (timer >= 300.0f || pressed) {
            prompt->FadeOut();
            timer = 0.0f;
            if (showBanner == 1) {
                state = STATE_BANNER_IN;
            } else {
                state = STATE_RESULT_OUT;
            }
            if (g_reverseRoundFlag == 1) {
                reverseMark->FadeOut();
            }
        }
        break;
    case STATE_RESULT_OUT:
        DrawResult(1.0f - timer / 40.0f);
        if (timer >= 40.0f) {
            timer = 0.0f;
            if (rank >= 0 && rank < 10) {
                if (cardInReader == 1) {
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
            SAFE_DELETE(banner);
            if (rank >= 0 && rank < 10) {
                if (cardInReader == 0) {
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
        entry = new NameEntry(HasKanaKeyboard());
        TitleDisplay_GetOrCreate()->Start(RES_TITLE_ENTER_NAME_GUIDE);
        state = STATE_NAME_ENTRY;
        break;
    case STATE_NAME_ENTRY:
        entry->Update();
        if (entry->IsDone() == 1) {
            unsigned short buf[5];
            CopyCardWide(buf, entry->name.c + 1, 5);
            unsigned short *p = buf;
            ClearEmptyMarks(p);
            name.c[0] = *p;
            for (int k = 1; k < 5; k++) name.c[k] = buf[k];
            delete entry;
            entry = 0;
            TitleDisplay_GetOrCreate()->Hide();
            TaEntry *rec = TaRecord_GetEntry_Current(rank);
            for (int k = 0; k < 6; k++) rec->name[k] = name.c[k];
            teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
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
        course->alpha = 0.0f;
        timer = 0.0f;
        state = STATE_REVEAL;
        if (has_title_changed() == 1 || cardInReader != 0) {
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
            } else if (cardInReader != 0) {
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
            if (cardInReader != 0) {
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
            int rev = GetReverseRound();
            int lng = GetLongRound();
            int cup = GetCupId();
            int cc = GetCcClass();
            int kart = GetKartVariant();
            int chara = GetChara();
            TaPassword_Build(g_playerData.name, chara, kart, cc, cup, lng, rev,
                             GetCoinMilage(&g_playerData) + GetEarnedCoins(), g_playerData.title,
                             g_playerData.titleParam, g_playerData.titleName, 1, g_totalRaceTime);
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
        if (coin->state == CoinContinue::STATE_DONE) {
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
    course->AdvanceAnim(0.0165f);
    prompt->Tick();
    RumbleUpdate();
    reverseMark->Update();
}

/* The black fade over everything, then (until done) the course picture
 * with a brown band, the skip prompt, the first-clear banner, and the
 * title, coin, entry and record panels during their steps. */
void clCSSceneAccoladeTA::Draw() {
    {
        ResCtrl bg;
        unsigned int c = 255.0f * fade;
        bg.FillScreen();
        bg.SetColor(c);
        bg.DrawOnce(7);
    }
    if (done != 1) {
        course->Draw();
        {
            ResCtrl band;
            unsigned int c2 = Color_PackRGBA(0x3C, 0x28, 0x0A, (int)(64.0f * course->alpha));
            band.FillScreen();
            band.SetColor(c2);
            band.DrawOnce(0);
        }
        prompt->Draw();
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
        reverseMark->Draw();
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}
clCSSceneAccoladeTA::clCSSceneAccoladeTA()
    : state(STATE_FADE_IN), timer(0.0f), unused18(0), cardInReader(0), rank(-1), showBanner(0), time(0.0f), best(-1.0f),
      fade(1.0f), credit(0), record(0), banner(0), title(0), coin(0), entry(0),
      prompt(new SpritePairOwner(SPR_ANI_PEDAL_A, -1, RES_JOU_CAPTION_SKIP, -1, 4)), course(new Sprite(SPR_TAB_BGIMG, 0)), reverseMark(new ReverseMark) {
    rank = TaRecord_GetLastInsertedRank();
    cardInReader = Card_IsCardInReader();
    showBanner = RoundResult_GetInstance()->firstClear;
    time = g_totalRaceTime;
    for (int k = 0; k < 6; k++) {
        name.c[k] = 0;
    }
    best = time;
    g_taRaceRecord.Set(g_kartVariant, g_characterId, g_ccClass, g_reverseRoundFlag == 1 ? 1 : 0, g_longRoundFlag, g_cupId,
                       1000.0f * g_totalRaceTime);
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
    if (cardInReader == 0) {
        StoreTaRun(g_playerData, g_taRaceRecord);
    }
    int res;
    MakeDigits(res);
    record = new clCSPartsTARanking;
    record->obj = 1;
    record->Start();
    title = dynamic_cast<clCSSceneGetTitle *>(clCSSceneGetTitle_Create());
    showBanner = RoundResult_GetInstance()->firstClear;
    prompt->Reset();
    prompt->SetFrontPos(286.0f, 454.0f);
    prompt->SetFrontHandlePos(345.0f, 450.0f);
    entry = 0;
    course->layer = 0;
    course->SetPos(320.0f, 240.0f);
    SetCourseAnim(course.get(), RES_BG_MR_5A, 0);
    SetCourseAnim(course.get(), RES_BG_MR_5B, 1);
    course->Preload();
    course->alpha = 1.0f;
    reverseMark->sprite->layer = 5;
    float markX = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
    reverseMark->sprite->x = markX;
    reverseMark->sprite->y = 32.0f;
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
}
clCSSceneAccoladeTA::~clCSSceneAccoladeTA() {
    for (int i = 0; i < 9; i++) {
        SAFE_DELETE(digits[i]);
    }
    SAFE_DELETE(credit);
    SAFE_DELETE(record);
    SAFE_DELETE(banner);
    if (entry) {
        delete entry;
    }
    if (title != 0) {
        title->Destroy();
    }
    if (coin != 0) {
        delete coin;
    }
}
