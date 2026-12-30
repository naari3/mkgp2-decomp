/* resultscene (0x8015BED4..0x8015F0FC): clCSSceneEnding, the ending scene,
 * and its tasks: the staff roll (clStaffrollTask), the accolade
 * (clAccoladeTask) and the messages (clMessageTask). */
/* -inline deferred -sym on. ~auto_ptr<Sprite> and the
 * inline half of clCSSceneEnding::clTaskInterface (types/clCSSceneEnding.h)
 * are generated behind clCSSceneEnding::Update, which names them, and sit
 * in their headers' .text behind this file's; the static initializer follows
 * them. */
#include "game/SpriteAnimIds.h"
#include "game/InputButtons.h"
#include "game/Clamp.h"
#include "game/SoundIds.h"
#include "game/types/InputManager.h"
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/resultscene_shared.h"
#include "game/speed_curves.h"
#include "game/unused_zero.h"
#include "game/clGame.h"
#include "game/clsound/ClSound.h"
#include <vector>
#include "dolphin/gx/GXManage.h"
#include "game/types/clCSSceneEnding.h"

extern const int kResultKartOrder[CHARA_COUNT] = {
    CHARA_MARIO, CHARA_PACMAN, CHARA_MAMETCH, CHARA_LUIGI, CHARA_TOAD,
    CHARA_PEACH, CHARA_DK, CHARA_YOSHI, CHARA_MSPACMAN,
    CHARA_BLINKY, CHARA_WARIO, CHARA_WALUIGI, CHARA_BOWSER
};
extern const Vec kResultModelPosA = {0.0f, 0.0f, -5.0f};
extern const Vec kResultModelPosB = {0.0f, 0.0f, -5.0f};
extern const float kStaffRollColors[3][4] = {
    {1.0f, 0.0f, 0.0f, 1.0f},
    {1.0f, 0.5f, 0.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},
};

/* The staff roll. Each line keeps its strlen, measured when the game starts
 * (the static initialiser at the end of the file). */
#define STAFF(text, y, color, big) { text, strlen(text), y, -1, color, big }
ResultMessageRecord g_resultMessageRecords[99] = {
    STAFF("BANDAI NAMCO GAMES", 24.0f, 0, 1),
    STAFF(" PRODUCTION STAFF", 48.0f, 0, 1),
    STAFF("PRODUCER", 96.0f, 0, 1),
    STAFF("SHIN-ICHI ODAKE", 120.0f, 2, 0),
    STAFF("DIRECTOR", 168.0f, 0, 1),
    STAFF("TETSUYA SHINODA", 192.0f, 2, 0),
    STAFF("PLANNING ADVISERS", 240.0f, 0, 1),
    STAFF("JYUN-ICHIRO KOYAMA", 264.0f, 2, 0),
    STAFF("PROCESS MANAGER", 312.0f, 0, 1),
    STAFF("YOSHIAKI NAKAUMA", 336.0f, 2, 0),
    STAFF("ELECTRICAL ENGINEERS", 384.0f, 0, 1),
    STAFF("KOUICHI ASANO", 408.0f, 2, 0),
    STAFF("FUMIO MUNEKATA", 432.0f, 2, 0),
    STAFF("MECHANICAL ENGINEERS", 480.0f, 0, 1),
    STAFF("OA", 504.0f, 2, 0),
    STAFF("KAZUYA KUWASAWA", 528.0f, 2, 0),
    STAFF("YASUHIRO WAKATSUKI", 552.0f, 2, 0),
    STAFF("INDUSTRIAL &", 600.0f, 0, 1),
    STAFF(" GRAPHIC DESIGNERS", 624.0f, 0, 1),
    STAFF("KAZUO UTSUKI", 648.0f, 2, 0),
    STAFF("GRAPHIC SUPPORT", 696.0f, 0, 1),
    STAFF("MISAO YOSHIDA", 720.0f, 2, 0),
    STAFF("SOUND STAFF", 768.0f, 0, 1),
    STAFF("YOSHIE ARAKAWA", 792.0f, 2, 0),
    STAFF("KOJI NAKAGAWA", 816.0f, 2, 0),
    STAFF("YURI MISUMI", 840.0f, 2, 0),
    STAFF("SOUND SUPPORT", 888.0f, 0, 1),
    STAFF("MASAKO OGAMI", 912.0f, 2, 0),
    STAFF("PROGRAMMING ADVISER", 960.0f, 0, 1),
    STAFF("YOSHIKAZU TAKENAKA", 984.0f, 2, 0),
    STAFF("LOCALIZATION STAFF", 1032.0f, 0, 1),
    STAFF("YUTA FUJISHIGE", 1056.0f, 2, 0),
    STAFF("JASON ARNEY", 1080.0f, 2, 0),
    STAFF("CASEY UTSUNOMIYA", 1104.0f, 2, 0),
    STAFF("     OTHER     ", 1152.0f, 0, 1),
    STAFF("PRODUCTION STAFF", 1176.0f, 0, 1),
    STAFF("KAZUO　SHIOMI", 1200.0f, 2, 0),
    STAFF("SAYAKA YAMATO", 1224.0f, 2, 0),
    STAFF("SEIJI OOSHIMA", 1248.0f, 2, 0),
    STAFF("MASAMI YAMANA", 1296.0f, 2, 0),
    STAFF("AG+MM2+R+T+K+K+M+S", 1320.0f, 2, 0),
    STAFF("MASAHIKO HIDAKA", 1344.0f, 2, 0),
    STAFF("HIROSHI IMAMURA", 1368.0f, 2, 0),
    STAFF("HIDEHIKO MOTONO", 1416.0f, 2, 0),
    STAFF("DAISUKE MIYAHARA", 1440.0f, 2, 0),
    STAFF("KAZUHITO USUI", 1464.0f, 2, 0),
    STAFF("MASASHI KAJIKAWA", 1488.0f, 2, 0),
    STAFF("MIHO HAYASHI", 1512.0f, 2, 0),
    STAFF("SEIICHI FUDO", 1536.0f, 2, 0),
    STAFF("KAZUKI KAWAMURA", 1560.0f, 2, 0),
    STAFF("MEGUMI YAMASHITA", 1584.0f, 2, 0),
    STAFF("SHIKANA KIMURA", 1608.0f, 2, 0),
    STAFF("NAOKI MATSUE", 1632.0f, 2, 0),
    STAFF("YUKI YAMAMOTO", 1656.0f, 2, 0),
    STAFF("SPECIAL THANKS", 1728.0f, 0, 1),
    STAFF("SHIGERU MIYAMOTO", 1776.0f, 2, 0),
    STAFF("(NINTENDO)", 1800.0f, 2, 0),
    STAFF("SHINJI HATANO", 1848.0f, 2, 0),
    STAFF("(NINTENDO)", 1872.0f, 2, 0),
    STAFF("HISASHI YUASA", 1920.0f, 2, 0),
    STAFF("(NINTENDO)", 1944.0f, 2, 0),
    STAFF("TADASHI SUGIYAMA", 1992.0f, 2, 0),
    STAFF("(NINTENDO)", 2016.0f, 2, 0),
    STAFF("JUN HIGASHIYAMA", 2064.0f, 2, 0),
    STAFF("(NINTENDO)", 2088.0f, 2, 0),
    STAFF("WATARU YAMAGUCHI", 2136.0f, 2, 0),
    STAFF("(NINTENDO)", 2160.0f, 2, 0),
    STAFF("AYA OYAMA", 2208.0f, 2, 0),
    STAFF("(NINTENDO)", 2232.0f, 2, 0),
    STAFF("YUSUKE NAKANO", 2280.0f, 2, 0),
    STAFF("(NINTENDO)", 2304.0f, 2, 0),
    STAFF("NARUHISA KAWANO", 2352.0f, 2, 0),
    STAFF("(NINTENDO)", 2376.0f, 2, 0),
    STAFF("KAZUE MURASE", 2448.0f, 2, 0),
    STAFF("(BANDAI)", 2472.0f, 2, 0),
    STAFF("MITSURU KATO", 2544.0f, 2, 0),
    STAFF("(WiZ)", 2568.0f, 2, 0),
    STAFF("NAOKO KUBO", 2616.0f, 2, 0),
    STAFF("(WiZ)", 2640.0f, 2, 0),
    STAFF("JINCO", 2712.0f, 2, 0),
    STAFF("NINTENDO MARIOKART", 2784.0f, 2, 0),
    STAFF("PROJECT TEAM", 2808.0f, 2, 0),
    STAFF("BANDAI NAMCO GAMES", 2856.0f, 2, 0),
    STAFF("WANGAN MIDNIGHT", 2880.0f, 2, 0),
    STAFF("PROJECT TEAM", 2904.0f, 2, 0),
    STAFF("BANDAI NAMCO GAMES", 2952.0f, 2, 0),
    STAFF("AM SALES GROUP", 2976.0f, 2, 0),
    STAFF("BANDAI NAMCO GAMES", 3024.0f, 2, 0),
    STAFF("AM PRODUCTION GROUP", 3048.0f, 2, 0),
    STAFF("ALL MEMBERS OF", 3096.0f, 2, 0),
    STAFF("BANDAI NAMCO GAMES", 3120.0f, 2, 0),
    STAFF("AM COMPANY", 3144.0f, 2, 0),
    STAFF("FONT PROVIDER", 3216.0f, 0, 1),
    STAFF("?RYOBI LIMITED", 3264.0f, 2, 0),
    STAFF("THE TYPEFACES", 3312.0f, 2, 0),
    STAFF("INCLUDED HEREIN", 3336.0f, 2, 0),
    STAFF("ARE DEVELOPED BY", 3360.0f, 2, 0),
    STAFF("DYNACOMWARE.", 3384.0f, 2, 0),
    { 0, 0, 0.0f, 0, 0, 0 }
};
#undef STAFF
/* First sprite of the 13-frame ending picture set of each class (the
 * ending / 2). */
extern const short g_resultFrameAnimBase[3] = {
    RES_ENDING_50CC_01, RES_ENDING_100CC_01, RES_ENDING_150CC_01
};
extern const int EndingIntroSpriteIds[6] = {
    SPR_ANI_RES_CLEAR_50CC, SPR_ANI_RES_CLEAR_SP50CC, SPR_ANI_RES_CLEAR_100CC,
    SPR_ANI_RES_CLEAR_SP100CC, SPR_ANI_RES_CLEAR_150CC, SPR_ANI_RES_CLEAR_SP150CC,
};

void clCSSceneEnding::clTaskInterface::Update() {}

void clCSSceneEnding::clTaskInterface::Draw() {}

unsigned char clMessageTask::IsFinished() {
    return done;
}

void clMessageTask::Draw() {
    if (done != 1) {
        message.DrawOnce(3);
        sprite->Draw();
    }
}

inline void clMessageTask::SetAlpha(float t) {
    sprite->alpha = t;
    message.SetColor(0xFFFFFF00 | (unsigned char)((int)(255.0f * t)));
}

/* The ending message: fades in over 30 frames, holds up to 600 frames or
 * until the item button or the pedal, fades out over 30. */
void clMessageTask::Update() {
    if (done == 1) {
        return;
    }
    InputPlayer *pl = GetInputManager()->GetPlayer(0);
    switch (phase) {
    case MESSAGE_FADE_IN: {
        SetAlpha((float)timer / 30.0f);
        if (timer >= 30) {
            timer = 0;
            phase++;
        }
        break;
    }
    case MESSAGE_HOLD:
        if (timer >= 600 || pl->GetPressed(INPUT_ITEM) || pl->GetAccelerator() >= 0.7f) {
            timer = 0;
            phase++;
        }
        break;
    case MESSAGE_FADE_OUT: {
        SetAlpha(1.0f - (float)timer / 30.0f);
        if (timer >= 30) {
            timer = 0;
            done = 1;
            phase++;
        }
        break;
    }
    }
    timer++;
    sprite->AdvanceAnim(0.0165f);
}

clMessageTask::~clMessageTask() {
    if (idx % 2 == 0) {
        clSound::stop(SE_RESULT_MESSAGE_1);
    } else {
        clSound::stop(SE_RESULT_MESSAGE_2);
    }
}

/* Draws the podium, confetti, dim and fade, and from the accolade on its
 * animation, once per Update. */
void clAccoladeTask::Draw() {
    if (drawPending) {
        platform->Render();
        confetti->Draw();
        dim.DrawOnce(0);
        fade.DrawOnce(7);
        if (stage >= STAGE_ACCOLADE) {
            sprite->Draw();
        }
        for (int i = 0; i < 8; i++) {
            SpriteHandle_DrawSingleLayer(i);
        }
        HSD_StateInvalidate(HSD_STATE_ALL);
        drawPending = 0;
    }
}

/* Plays the fanfare, fades in (30 frames), holds up to 90 (or decide),
 * dims (30), plays the accolade animation, shows it up to 60 more (or
 * decide) and fades out over 80. */
void clAccoladeTask::Update() {
    if (stage == STAGE_DONE) {
        return;
    }
    if (!soundStarted && SoundMgr_Play(sound)) {
        soundStarted = 1;
    }
    bool pressed = teSingleton<clMenuInput>::GetInstance()->command == MENUCMD_DECIDE;
    switch (stage) {
    case STAGE_FADE_IN: {
        unsigned char c = (int)(255.0f * (1.0f - timer / 30.0f));
        fade.SetColor(c);
        if (timer >= 30.0f) {
            timer = 0.0f;
            stage = STAGE_HOLD;
        }
        break;
    }
    case STAGE_HOLD:
        if (timer >= 90.0f || pressed) {
            timer = 0.0f;
            stage = STAGE_DIM;
        }
        break;
    case STAGE_DIM: {
        unsigned char c = (int)(90.0f * (timer / 30.0f));
        dim.SetColor(c);
        if (timer >= 30.0f) {
            timer = 0.0f;
            stage = STAGE_ACCOLADE;
            sprite->SetAnimTime(0.0f);
        }
        break;
    }
    case STAGE_ACCOLADE:
        if (!sprite->IsPlaying()) {
            timer = 0.0f;
            stage = STAGE_SHOW;
        }
        break;
    case STAGE_SHOW:
        if (timer >= 60.0f || pressed == 1) {
            timer = 0.0f;
            stage = STAGE_FADE_OUT;
        }
        break;
    case STAGE_FADE_OUT: {
        unsigned char c = (int)(255.0f * (timer / 80.0f));
        fade.SetColor(c);
        if (timer >= 80.0f) {
            timer = 0.0f;
            stage = STAGE_DONE;
        }
        break;
    }
    }
    timer += 1.0f;
    platform->Update();
    confetti->Update();
    if (stage >= STAGE_ACCOLADE) {
        sprite->AdvanceAnim(0.0165f);
    }
    if (!drawPending) {
        drawPending = 1;
    }
}

unsigned char clAccoladeTask::IsFinished() {
    return stage == STAGE_DONE;
}

clAccoladeTask::~clAccoladeTask() {
    delete sprite;
    delete confetti;
    delete platform;
    SpriteHandle_ResetAll();
}

/* The slides, the stars, the karts and the fade, once per Update. */
void clStaffrollTask::Draw() {
    if (drawPending) {
        Fade_Draw(slides);
        SpriteHandle_DrawSingleLayer(0);
        ResultFlakes_Draw(flakes);
        SpriteHandle_DrawAllLayersThunk2();
        KartSet_Draw(karts);
        fadeQuad.DrawOnce(7);
        HSD_StateInvalidate(HSD_STATE_ALL);
        drawPending = 0;
    }
}

/* Throws a shooting star every 60..159 frames until stopped; each falls
 * with gravity, leaving a sparkle every fourth frame, until it is below
 * the screen. */
void ResultFlakes::Update() {
    if (!stopped) {
        if (++timer >= interval) {
            Spawn();
            timer = 0;
            interval = rand() % 100 + 60;
        }
    }
    for (int i = 0; i < 3; ++i) {
        if (e[i].on >= 0) {
            e[i].vy += 0.1f;
            e[i].x += e[i].vx;
            e[i].y += e[i].vy;
            e[i].on++;
            if ((e[i].on & 3) == 0) {
                ResultStar *entry = &e[i];
                for (int j = 0; j < 10; ++j) {
                    ResultSparkle *sub = &entry->subs[j];
                    if (sub->n < 0) {
                        sub->n = 0;
                        sub->x = (0.1f * (float)(rand() % 70) + e[i].x) + 0.5f;
                        sub->y = (e[i].y - 0.1f * (float)(rand() % 150)) - 5.0f;
                        sub->z = e[i].z;
                        break;
                    }
                }
            }
            ResultStar_AdvanceSparkles(&e[i]);
            if (e[i].y >= 550.0f) ResultStar_Reset(&e[i]);
        }
    }
}

/* Draws a staff roll line in the ending font, one character every 15,
 * fading out from y 300 down: letters (either case, upper-case glyphs but
 * a small i of its own), the one digit 2, . < > ( ) + - & and ? for the
 * copyright sign; any other character leaves a gap. */
void EndingText_Draw(void *unused, float x, float y, int color, const char *text) {
    if (!text) return;
    unsigned long length = strlen(text);
    float alpha = 1.0f;
    if (y >= 300.0f) { alpha -= (y - 300.0f) / 32.0f; }
    const float *b;
    const float *g;
    const float *r = kStaffRollColors[color];
    b = r + 2;
    g = r + 1;
    for (unsigned int i = 0; i < length; ++i, ++text) {
        if (!*text) return;
        if (*text == 'i') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_SMALL_I);
        } else if (*text >= 'A' && *text <= 'Z') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, *text + (RES_ENDING_FONT_A - 'A'));
        } else if (*text >= 'a' && *text <= 'z') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, *text + (RES_ENDING_FONT_A - 'a'));
        } else if (*text == '.') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_DOT);
        } else if (*text == '<') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_LEFT_QUOTE);
        } else if (*text == '>') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_RIGHT_QUOTE);
        } else if (*text == '(') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_LEFT_PAREN);
        } else if (*text == ')') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_RIGHT_PAREN);
        } else if (*text == '2') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_2);
        } else if (*text == '?') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_COPYRIGHT);
        } else if (*text == '+') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_PLUS);
        } else if (*text == '-') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_MINUS);
        } else if (*text == '&') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, RES_ENDING_FONT_AMPERSAND);
        }
    }
}

/* The staff roll: from frame 150 the slides change every 211 frames (192
 * after the 100cc and 150cc endings), the karts drive in at 60 and 2575,
 * the stars stop at 2842, the credits scroll up, and from 3042 the closing
 * notices rise into place. The item button or the pedal fades the music and the screen out
 * early. */
void clStaffrollTask::Update() {
    float a;
    timer += 1.0f;
    if (timer > 150.0f) {
        float lim;
        if (ccClass == 0) {
            lim = 211.0243f;
        } else {
            lim = 192.48398f;
        }
        if ((wait += 1.0f) > lim) {
            Fade_Next(slides);
            wait = 0.0f;
        }
        Fade_Update(slides);
    }
    if (timer == 60.0f) {
        karts->on = 1;
    }
    if (timer == 2575.0f) {
        karts->on2 = 1;
    }
    KartSet_Update(karts);
    if (timer == 2842.0f) {
        flakes->stopped = 1;
    }
    flakes->Update();
    float base = 1.2785f * (timer - 20.0f) + -332.0f;
    for (int i = 0;; i++) {
        const char *text = g_resultMessageRecords[i].text;
        if (!text) {
            break;
        }
        float y = g_resultMessageRecords[i].y - base;
        if (y > -32.0f && y < 332.0f) {
            float x = g_resultMessageRecords[i].big == 1 ? 280.0f : 312.0f;
            EndingText_Draw(this, x, y, g_resultMessageRecords[i].color, text);
        }
    }
    if (timer == 3042.2917f) {
        backdrop.SetColor(-0x100);
    }
    if (timer > 3042.2917f) {
        a = 480.0f - Saturate<float>(1.5f * (timer - 3042.2917f), 0.0f, 480.0f);
        if (fade < 0.0f && timer - 3042.2917f - 460.0f >= 0.0f) {
            fade = 0.0f;
        }
        if (region != REGION_JPN) {
            Draw2D_SpriteAlpha(5, 320.0f, 165.0f + a, 1.0f, RES_ED_PRODUCED_BY_BNG_E);
            Draw2D_SpriteAlpha(5, 320.0f, 407.0f + a, 1.0f, RES_ED_TRADEMARKS_E);
            Draw2D_SpriteAlpha(5, 96.0f, 418.0f + a, 1.0f, RES_ED_YEAR_2007_E);
        } else {
            Draw2D_SpriteAlpha(5, 320.0f, 165.0f + a, 1.0f, RES_ED_PRODUCED_BY_BNG);
            Draw2D_SpriteAlpha(5, 320.0f, 407.0f + a, 1.0f, RES_ED_TRADEMARKS);
            Draw2D_SpriteScaledAlpha(5, 100.5f, 419.5f + a, 1.05f, 1.0f, 1.0f, RES_ED_YEAR_2007_E);
        }
    }
    if ((GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM) ||
         GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL)) &&
        fade < 0.0f) {
        if (clSound::isStreamPlaying(BGM_SYS_END)) {
            clSound::fadeStream(BGM_SYS_END, 1);
        }
        fade = 0.0f;
    }
    if (fade >= 0.0f) {
        if ((fade += 1.0f) > 30.0f) {
            fade = 30.0f;
        }
        DrawScreenFill(0, 0.0f, 0.0f, 0.0f, fade / 30.0f);
        unsigned char c = (int)(255.0f * (fade / 30.0f));
        fadeQuad.SetColor(c);
    }
    if (!drawPending) {
        drawPending = 1;
    }
}

unsigned char clStaffrollTask::IsFinished() {
    if (timer > 3572.2917f || fade >= 30.0f) {
        return 1;
    }
    return 0;
}

clStaffrollTask::~clStaffrollTask() {
    delete flakes;
    delete slides;
    delete karts;
    SpriteHandle_ResetAll();
}

clSceneInterface *clCSSceneEnding_Create(int cup) {
    return new clCSSceneEnding(cup);
}

void clCSSceneEnding::Destroy() {
    delete this;
}

clCSSceneEnding::~clCSSceneEnding() {
    if (task) {
        delete task;
    }
    clSound::stopStreamIfPlaying(BGM_SYS_END);
}

/* The staff roll after ending `cup` (0..5): karts, slides and snow, the caption backdrop
 * and the region's ending textures preloaded. */
clStaffrollTask::clStaffrollTask(int cup) {
    SpriteHandle_ResetAll();
    region = Backup_GetRegion();
    ccClass = cup / 2;
    idx = cup;
    timer = 0.0f;
    drawPending = 0;
    unused18 = 0;
    wait = 0.0f;
    unused20 = -1;
    unused24 = 0.0f;
    fade = -1.0f;
    karts = new ResultKartSet;
    slides = new ResultFade(ccClass);
    flakes = new ResultFlakes;
    backdrop.mode = RESCTRL_TEV_COLOR;
    backdrop.SetSize(370.0f, 38.0f);
    backdrop.Show(455.0f, 322.0f);
    backdrop.colors[1] = 0;
    backdrop.colors[2] = 0;
    backdrop.colors[0] = 0xff;
    backdrop.colors[3] = 0xff;
    fadeQuad.FillScreen();
    fadeQuad.SetColor(0);
    for (int i = 0; i < 13; i++) {
        PreloadResource(g_resultFrameAnimBase[ccClass] + i);
    }
    for (int i = RES_ENDING_FONT_A; i <= RES_ENDING_FONT_A + 72; i++) {
        PreloadResource(i);
    }
    if (region == REGION_ENG) {
        PreloadResource(RES_ED_PLAY_E);
        PreloadResource(RES_ED_PRODUCED_BY_E);
        PreloadResource(RES_ED_COPYRIGHT);
    } else {
        PreloadResource(RES_ED_PLAY);
        PreloadResource(RES_ED_PRODUCED_BY);
        PreloadResource(RES_ED_COPYRIGHT_E);
    }
    PreloadResource(RES_NAMCO_LOGO);
    clSound::playBgm(BGM_SYS_END);
}

unsigned char IsCardPlayAvailable();
extern "C" bool PlayerData_IsUraUnlocked(const PlayerData *, int);
/* The ending message over its plate animation: the URA cups opening on even
 * endings, the 4000-coin hint on odd ones, each with its sound. */
inline clMessageTask::clMessageTask(int i) :
    idx(i), timer(0), phase(0), done(0), sprite(new Sprite(SPR_ANI_SGPLATE_EF_ADD, 1, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 0.0f)) {
    message.Show(320.0f, 240.0f);
    if (idx % 2 == 0) {
        message.resId = RES_ENDING_URA_CUP;
        SoundMgr_Play(SE_RESULT_MESSAGE_1);
    } else {
        message.resId = RES_ENDING_4000_COINS;
        SoundMgr_Play(SE_RESULT_MESSAGE_2);
    }
    message.SetColor(0xffffff00);
}

/* The accolade for ending i: the fanfare, confetti, the player's
 * character on the podium and ending i's intro animation, starting black. */
inline clAccoladeTask::clAccoladeTask(int i) {
    SpriteHandle_ResetAll();
    idx = i;
    stage = STAGE_FADE_IN;
    timer = 0.0f;
    drawPending = 0;
    sound = SE_FANFARE;
    soundStarted = 0;
    confetti = new ConfettiField;
    platform = new clCSPartsPlatform(0);
    platform->Spawn(0, g_characterId);
    sprite = new Sprite(EndingIntroSpriteIds[i]);
    dim.FillScreen();
    dim.SetColor(0);
    fade.FillScreen();
    fade.SetColor(0xff);
}

/* Run the tasks of the ending one after another (see types/clCSSceneEnding.h). */
void clCSSceneEnding::Update() {
    if (done) {
        return;
    }
    if (!task) {
        if (!IsCardPlayAvailable()) {
            switch (state) {
            case 0:
                task = new clStaffrollTask(cup);
                break;
            case 1:
                if (cup % 2 == 0) {
                    if (PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
                        task = new clMessageTask(cup);
                    } else {
                        ++state;
                    }
                } else {
                    ++state;
                }
                break;
            default:
                done = 1;
                break;
            }
        } else {
            switch (state) {
            case 0:
                task = new clAccoladeTask(cup);
                break;
            case 1:
                task = new clStaffrollTask(cup);
                break;
            case 2:
                task = new clMessageTask(cup);
                break;
            default:
                done = 1;
                break;
            }
        }
    } else if (task->IsFinished()) {
        GXDrawDone();
        delete task;
        task = 0;
        ++state;
    } else {
        task->Update();
    }
}

/* 0x8015BED4..0x8015BF18: draw the running task of the ending. */

void clCSSceneEnding::Draw() {
    if (!done && task) {
        task->Draw();
    }
}
