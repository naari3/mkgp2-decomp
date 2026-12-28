/* resultscene (0x8015BED4..0x8015F0FC): clCSSceneEnding, the ending scene,
 * and its tasks: the staff roll (clStaffrollTask), the accolade
 * (clAccoladeTask) and the messages (clMessageTask). */
/* -inline deferred -sym on. ~SpriteHolder (resultscene_shared.h) and the
 * inline half of clCSSceneEnding::clTaskInterface (types/clCSSceneEnding.h)
 * are generated behind clCSSceneEnding::Update, which names them, and sit
 * in their headers' .text behind this file's. The static initializer
 * follows them: see types/StrippedHeaderFunction.h (fakematch, a stand-in
 * for whatever the original generated last). Tried instead: the weak
 * clSceneInterface table (its destructor is generated behind
 * clCSSceneEnding_Create, not last). */
#include <vector>
#include "game/types/InputManager.h"
#include "game/types/ResCtrl.h"
#define STRIPPED_HEADER_FUNCTION resultscene_StrippedHeaderFunction
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/types/StrippedHeaderFunction.h"
#include "game/resultscene_shared.h"

#include "game/speed_curves.h"
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
extern "C" {
extern const int kResultKartOrder[13] = {0, 8, 12, 1, 5, 3, 6, 7, 9, 10, 2, 11, 4};
extern const float kResultModelPosA[3] = {0.0f, 0.0f, -5.0f};
extern const float kResultModelPosB[3] = {0.0f, 0.0f, -5.0f};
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
/* First sprite of the 13-frame ending picture set per cup half. */
extern const short g_resultFrameAnimBase[4] = {7572, 7546, 7559, 0};
extern const int EndingIntroSpriteIds[6] = {
    0x79, 0x7D, 0x77, 0x7B, 0x78, 0x7C,
};
}

void clCSSceneEnding::clTaskInterface::Update() {}

void clCSSceneEnding::clTaskInterface::Draw() {}

unsigned char clMessageTask::IsFinished() {
    return done;
}

void clMessageTask::Draw() {
    if (done != 1) {
        message.DrawOnce(3);
        ((Sprite *)sprite.s)->Draw();
    }
}

void clMessageTask::Update() {
    InputPlayer *pl;
    if (done == 1) {
        return;
    }
    pl = GetInputManager()->GetPlayer(0);
    switch (phase) {
    case 0: {
        float t = (float)timer / 30.0f;
        unsigned int c;
        ((Sprite *)sprite.s)->alpha = t;
        c = (0xFFFFFF00 | (unsigned char)((int)(255.0f * t)));
        message.SetColor(c);
        if (timer >= 30) {
            timer = 0;
            phase++;
        }
        break;
    }
    case 1:
        if (timer >= 600 || pl->GetPressed(0x2000) || pl->GetAccelerator() >= 0.7f) {
            timer = 0;
            phase++;
        }
        break;
    case 2: {
        float t = 1.0f - (float)timer / 30.0f;
        unsigned int c;
        ((Sprite *)sprite.s)->alpha = t;
        c = (0xFFFFFF00 | (unsigned char)((int)(255.0f * t)));
        message.SetColor(c);
        if (timer >= 30) {
            timer = 0;
            done = 1;
            phase++;
        }
        break;
    }
    }
    timer++;
    ((Sprite *)sprite.s)->AdvanceAnim(0.0165f);
}

clMessageTask::~clMessageTask() {
    if (idx % 2 == 0) {
        ClSound_Stop(0x20);
    } else {
        ClSound_Stop(0x21);
    }
}

void clAccoladeTask::Draw() {
    int i;
    if (drawPending) {
        platform->Render();
        confetti->Draw();
        dim.DrawOnce(0);
        fade.DrawOnce(7);
        if (stage >= STAGE_ACCOLADE) {
            sprite->Draw();
        }
        for (i = 0; i < 8; i++) {
            SpriteHandle_DrawSingleLayer(i);
        }
        HSD_StateInvalidate(-1);
        drawPending = 0;
    }
}

void clAccoladeTask::Update() {
    if (stage == STAGE_DONE) {
        return;
    }
    if (!soundStarted) {
        if (SoundMgr_Play(sound)) {
            soundStarted = 1;
        }
    }
    bool pressed = MenuInput_Get()->held == 1;
    switch (stage) {
    case STAGE_FADE_IN: {
        unsigned int c = (unsigned char)(int)(255.0f * (1.0f - timer / 30.0f));
        fade.SetColor(c);
        if (timer >= 30.0f) {
            timer = 0.0f;
            stage = STAGE_HOLD;
        }
        break;
    }
    case STAGE_HOLD:
        if (timer >= 90.0f || (unsigned char)pressed) {
            timer = 0.0f;
            stage = STAGE_DIM;
        }
        break;
    case STAGE_DIM: {
        unsigned int c = (unsigned char)(int)(90.0f * (timer / 30.0f));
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
        if (timer >= 60.0f || (unsigned char)pressed == 1) {
            timer = 0.0f;
            stage = STAGE_FADE_OUT;
        }
        break;
    case STAGE_FADE_OUT: {
        unsigned int c = (unsigned char)(int)(255.0f * (timer / 80.0f));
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

void clStaffrollTask::Draw() {
    if (drawPending) {
        Fade_Draw(slides);
        SpriteHandle_DrawSingleLayer(0);
        ResultFlakes_Draw(flakes);
        SpriteHandle_DrawAllLayersThunk2();
        KartSet_Draw(karts);
        fadeQuad.DrawOnce(7);
        HSD_StateInvalidate(-1);
        drawPending = 0;
    }
}

extern "C" {
void ResultFlakes::Update() {
    if (!this->stopped) {
        if (++this->timer >= this->interval) {
            ResultFlakes_Spawn(this);
            this->timer = 0;
            this->interval = rand() % 100 + 60;
        }
    }
    for (int i = 0; i < 3; ++i) {
        if (this->e[i].on >= 0) {
            this->e[i].vy += 0.1f;
            this->e[i].x += this->e[i].vx;
            this->e[i].y += this->e[i].vy;
            this->e[i].on++;
            if ((this->e[i].on & 3) == 0) {
                ResultStar *entry = &this->e[i];
                for (int j = 0; j < 10; ++j) {
                    ResultSparkle *sub = &entry->subs[j];
                    if (sub->n < 0) {
                        sub->n = 0;
                        sub->x = (0.1f * (float)(rand() % 70) + this->e[i].x) + 0.5f;
                        sub->y = (this->e[i].y - 0.1f * (float)(rand() % 150)) - 5.0f;
                        sub->z = this->e[i].z;
                        break;
                    }
                }
            }
            ResultStar_AdvanceSparkles(&this->e[i]);
            if (this->e[i].y >= 550.0f) ResultStar_Reset(&this->e[i]);
        }
    }
}
}

extern "C" {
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
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc5, 0);
        } else if (*text >= 'A' && *text <= 'Z') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, *text + 0x1d60, 0);
        } else if (*text >= 'a' && *text <= 'z') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, *text + 0x1d40, 0);
        } else if (*text == '.') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbb, 0);
        } else if (*text == '<') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbc, 0);
        } else if (*text == '>') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbd, 0);
        } else if (*text == '(') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbe, 0);
        } else if (*text == ')') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbf, 0);
        } else if (*text == '2') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc0, 0);
        } else if (*text == '?') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc1, 0);
        } else if (*text == '+') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc2, 0);
        } else if (*text == '-') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc3, 0);
        } else if (*text == '&') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc4, 0);
        }
    }
}
}

void clStaffrollTask::Update() {
    int i;
    float a;
    timer += 1.0f;
    if (timer > 150.0f) {
        float lim;
        if (half == 0) {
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
    if (60.0f == timer) {
        karts->on = 1;
    }
    if (2575.0f == timer) {
        karts->on2 = 1;
    }
    KartSet_Update(karts);
    if (2842.0f == timer) {
        flakes->stopped = 1;
    }
    flakes->Update();
    {
        float base = 1.2785f * (timer - 20.0f) + -332.0f;
        for (i = 0;; i++) {
            const char *text = g_resultMessageRecords[i].text;
            float y;
            if (!text) {
                break;
            }
            y = g_resultMessageRecords[i].y - base;
            if (y > -32.0f && y < 332.0f) {
                float x = g_resultMessageRecords[i].big == 1 ? 280.0f : 312.0f;
                EndingText_Draw(this, x, y, g_resultMessageRecords[i].color, text);
            }
        }
    }
    if (3042.2917f == timer) {
        backdrop.SetColor(-0x100);
    }
    if (timer > 3042.2917f) {
        a = 480.0f - Saturate_Double(1.5f * (timer - 3042.2917f), 0.0f, 480.0f);
        if (fade < 0.0f && timer - 3042.2917f - 460.0f >= 0.0f) {
            fade = 0.0f;
        }
        if (region != 0) {
            Draw2D_SpriteAlpha(5, 320.0f, 165.0f + a, 1.0f, RES_ED_PRODUCED_BY_BNG_E, 0);
            Draw2D_SpriteAlpha(5, 320.0f, 407.0f + a, 1.0f, RES_ED_TRADEMARKS_E, 0);
            Draw2D_SpriteAlpha(5, 96.0f, 418.0f + a, 1.0f, RES_ED_YEAR_2007_E, 0);
        } else {
            Draw2D_SpriteAlpha(5, 320.0f, 165.0f + a, 1.0f, RES_ED_PRODUCED_BY_BNG, 0);
            Draw2D_SpriteAlpha(5, 320.0f, 407.0f + a, 1.0f, RES_ED_TRADEMARKS, 0);
            Draw2D_SpriteScaledAlpha(5, 100.5f, 419.5f + a, 1.05f, 1.0f, 1.0f, RES_ED_YEAR_2007_E, 0);
        }
    }
    if ((GetInputManager()->GetPlayer(0)->IsPressed(0x2000) ||
         GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL)) &&
        fade < 0.0f) {
        if (clStream_IsPlaying(BGM_SYS_END)) {
            clStream_fade(BGM_SYS_END, 1);
        }
        fade = 0.0f;
    }
    if (fade >= 0.0f) {
        unsigned int c;
        if ((fade += 1.0f) > 30.0f) {
            fade = 30.0f;
        }
        DrawScreenFill(0, 0.0f, 0.0f, 0.0f, fade / 30.0f);
        c = (unsigned char)(int)(255.0f * (fade / 30.0f));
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

extern "C" {
clSceneInterface *clCSSceneEnding_Create(int cup) {
    return new clCSSceneEnding(cup);
}
}

void clCSSceneEnding::Destroy() {
    delete this;
}

clCSSceneEnding::~clCSSceneEnding() {
    if (task) {
        delete task;
    }
    if (clStream_IsPlaying(BGM_SYS_END)) {
        clStream_stop(BGM_SYS_END);
    }
}

clStaffrollTask::clStaffrollTask(int cup) {
    SpriteHandle_ResetAll();
    region = Backup_GetRegion();
    half = cup / 2;
    idx = cup;
    timer = 0.0f;
    drawPending = 0;
    unused18 = 0;
    wait = 0.0f;
    unused20 = -1;
    unused24 = 0.0f;
    fade = -1.0f;
    karts = new ResultKartSet;
    slides = new ResultFade(half);
    flakes = new ResultFlakes;
    backdrop.mode = RESCTRL_TEV_COLOR;
    backdrop.width = 370.0f;
    backdrop.height = 38.0f;
    backdrop.flag = 1;
    backdrop.x = 455.0f;
    backdrop.y = 322.0f;
    backdrop.z = 1.0f;
    backdrop.colors[1] = 0;
    backdrop.colors[2] = 0;
    backdrop.colors[0] = 0xff;
    backdrop.colors[3] = 0xff;
    fadeQuad.mode = RESCTRL_TEV_COLOR;
    fadeQuad.width = 640.0f;
    fadeQuad.height = 480.0f;
    fadeQuad.flag = 1;
    fadeQuad.x = 320.0f;
    fadeQuad.y = 240.0f;
    fadeQuad.z = 1.0f;
    fadeQuad.SetColor(0);
    int i;
    for (i = 0; i < 13; i++) {
        PreloadResource(g_resultFrameAnimBase[half] + i);
    }
    for (i = 0x1da1; i <= 0x1de9; i++) {
        PreloadResource(i);
    }
    if (region == 2) {
        PreloadResource(RES_ED_PLAY_E);
        PreloadResource(RES_ED_PRODUCED_BY_E);
        PreloadResource(RES_ED_COPYRIGHT);
    } else {
        PreloadResource(RES_ED_PLAY);
        PreloadResource(RES_ED_PRODUCED_BY);
        PreloadResource(RES_ED_COPYRIGHT_E);
    }
    PreloadResource(RES_NAMCO_LOGO);
    ClSound_PlayBgmStream(BGM_SYS_END, 0);
    clStream_setVolume(BGM_SYS_END, ClSound_GetBgmVolume());
}

extern "C" {
#include "game/clGame.h"

unsigned char IsCardValid(); bool PlayerData_AllCupsCleared3rd(PlayerData *,int);
/* Not dolphin/gx/GXManage.h: its dolphin/types.h brings libc/string.h, whose
 * strlen disagrees with game/types/str_fns.h's in the PC port's build. */
void GXDrawDone();
}
inline Sprite::Sprite(int anim, int loop, float x, float y) {
    float scale = 1.0f;
    Sprite_CreateWithParams(this, anim, loop, x, y, scale, scale, 0.0f, 0.0f);
}
inline clMessageTask::clMessageTask(int i) :
    idx(i), timer(0), phase(0), done(0), sprite(new Sprite(0x99, 1, 320.0f, 240.0f)) {
    message.Show(320.0f, 240.0f, 1.0f);
    if (idx % 2 == 0) {
        message.resId = 0x179f;
        SoundMgr_Play(0x20);
    } else {
        message.resId = 0x17a0;
        SoundMgr_Play(0x21);
    }
    message.SetColor(0xffffff00);
}
inline clAccoladeTask::clAccoladeTask(int i) {
    SpriteHandle_ResetAll();
    idx = i;
    stage = STAGE_FADE_IN;
    timer = 0.0f;
    drawPending = 0;
    sound = 0x1f;
    soundStarted = 0;
    confetti = new ConfettiField;
    platform = new clCSPartsPlatform(0);
    platform->Spawn(0, g_characterId);
    sprite = new Sprite(EndingIntroSpriteIds[i], 1, 0);
    dim.mode = RESCTRL_TEV_COLOR;
    dim.SetSize(640.0f, 480.0f);
    dim.Show(320.0f, 240.0f, 1.0f);
    dim.SetColor(0);
    fade.mode = RESCTRL_TEV_COLOR;
    fade.SetSize(640.0f, 480.0f);
    fade.Show(320.0f, 240.0f, 1.0f);
    fade.SetColor(0xff);
}
/* Run the tasks of the ending one after another (see types/clCSSceneEnding.h). */
void clCSSceneEnding::Update() {
    if (done) {
        return;
    }
    if (!task) {
        if (!IsCardValid()) {
            switch (state) {
            case 0:
                task = new clStaffrollTask(cup);
                break;
            case 1:
                if (cup % 2 == 0) {
                    if (PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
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
    } else {
        if (task->IsFinished()) {
            GXDrawDone();
            delete task;
            task = 0;
            ++state;
        } else {
            task->Update();
        }
    }
}

/* 0x8015BED4..0x8015BF18: draw the running task of the ending. */
#include "game/types/clCSSceneEnding.h"

void clCSSceneEnding::Draw() {
    if (!done && task) {
        task->Draw();
    }
}
