/* clTitleDisp2, the HUD part that shows the player's title: its mark and its
 * name (clRankLog::GetTitleNameGlobal), not the player's own name. */
#include "game/TitleNameHudUpdate.h"
#include "game/types/clRankLog.h"
#include "game/types/ResCtrl.h"
#include "game/types/sjis_word.h"
#include "game/GameIds.h"
#include "game/types/clTitleDisp2.h"
#include "game/CounterPop.h"

/* FlowScene.h sees the TextManager destructor out of line; the stack
 * TextManager in Update emits it. */
#include "game/GlyphTable.h"
extern "C" {
#include "libc/string.h"
}

/* Title position, and the per-character scale and spacing of the title name
 * (index isEnglishVersion()). */
static const Vec2 sTitlePos = {132.0f, 448.0f};
static const float sCharScale[2] = {0.8f, 0.6f};
static const float sCharWidth[2] = {16.0f, 9.96f};

inline void clTitleDisp2::UpdateSprites() {
    if (title >= 0) {
        float off, x, y, s;
        off = slide->Value();
        y = sTitlePos.y;
        x = sTitlePos.x - off;
        s = scale->Value();
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetPos(sprites[0], x, y);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        {
            s *= sCharScale[isEnglishVersion()];
            for (int i = 1; i < count; i++) {
                x = xs[i - 1] - off;
                SpriteHandle_SetScale(sprites[i], s, s);
                SpriteHandle_SetPos(sprites[i], x, sTitlePos.y);
                SpriteHandle_SetActiveFlag(sprites[i], 1);
            }
        }
    }
}

clTitleDisp2::clTitleDisp2(int layer_)
    : layer(layer_), count(0), state(STATE_WAIT), title(-1), titleParam(0), titleName(-1),
      slide(new clFloatCounter), scale(new clFloatCounter) {
    int i;
    scale->Set(1.0f, 1.0f, 1);
    title = g_playerData.title;
    titleParam = g_playerData.titleParam;
    titleName = g_playerData.titleName;
    if (title < 0) {
        DebugPrintf("Cancel !!\n");
        return;
    }
    strncpy(name, teSingleton<clRankLog>::GetInstance()->GetTitleNameGlobal(), sizeof(name));
    slide->Set(320.0f, 0.0f, 7);
    for (i = 0; i < 24; i++) {
        sprites[i] = 0;
    }
    {
        char *p = name;
        int n = 0;
        while (*p != 0) {
            if (SJIS_WORD(p) & 0x8000) {
                p++;
            }
            p++;
            n++;
        }
        count = n + 1;
    }
    {
        ResCtrl rc;
        rc.resId = RES_CP_TITLE_BAR;
        if (g_gameMode == GAMEMODE_VS) {
            int buf = GetDisplayBufferIndex();
            if (buf >= 0 && buf <= 3) {
                rc.resId = buf + RES_CP_TITLE_BAR;
            }
        }
        sprites[0] = rc.CreateHandle(layer);
    }
    {
        ResCtrl rc;
        const float *ps = &sCharScale[isEnglishVersion()];
        const float *pw = &sCharWidth[isEnglishVersion()];
        float w = *pw;
        float span = 0.5f * (float)(count - 1);
        float x = (sTitlePos.x - span * w) + 0.5f * w;
        {
            TextManager text;
            int j;
            text.SetTexture(name);
            for (i = 1, j = 0; i < count; i++, j++) {
                int code;
                float s;
                rc.Clear();
                code = text.glyphs[j];
                if (code == 0xFFFF) {
                    break;
                }
                s = *ps;
                rc.resId = sGlyphTable[code].largeResource;
                rc.SetScale(s);
                xs[j] = x;
                x += *pw;
                sprites[i] = rc.CreateHandle(layer);
            }
            for (j = 0; j < count; j++) {
                SpriteHandle_SetActiveFlag(sprites[j], 0);
                SpriteHandle_RecomputeCull(sprites[j]);
            }
        }
    }
}

clTitleDisp2::~clTitleDisp2() {
    for (int i = 0; i < count; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" clTitleDisp2 *clTitleDisp2_Create(int layer) { return new clTitleDisp2(layer); }

extern "C" void clTitleDisp2_Load() { PreloadResource(RES_CP_TITLE_BAR); }
extern "C" void clTitleDisp2_Unload() { ReleaseResource(RES_CP_TITLE_BAR); }

/* The player's title in the race HUD (none when title < 0): slides in during
 * the countdown, pops at "GO", slides out when hideTimer runs out. */
void clTitleDisp2::Update() {
    if (title < 0) {
        return;
    }
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase <= 3) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            scale->Set(1.0f, 1.2f, 4);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (scale->Done()) {
            if (1.0f == scale->Value()) {
                state = STATE_SHOWN;
            }
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_SLIDE_OUT:
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            return;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    }
    if (hideTimer > 0) {
        hideTimer--;
        if (hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, 320.0f, 7);
        }
    }
    UpdateSprites();
    for (int j = 0; j < count; j++) {
        SpriteHandle_RecomputeCull(sprites[j]);
    }
    scale->Step();
    ScaleCounter_ContinuePop(scale);
}

void clTitleDisp2::Draw() {}

void clTitleDisp2::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1;
    }
}
