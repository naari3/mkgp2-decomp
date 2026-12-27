#define TITLENAMEHUDUPDATE_OWNER
#include "game/TitleNameHudUpdate.h"
#include "game/types/sjis_word.h"
#include "game/GameIds.h"
#include "game/types/clTitleDisp2.h"
#include "game/GlyphTable.h"

/* Title position, and the per-character scale and spacing of the name
 * (index isEnglishVersion()). */
static const Vec2 sTitlePos = {132.0f, 448.0f};
static const float sCharScale[2] = {0.8f, 0.6f};
static const float sCharWidth[2] = {16.0f, 9.96f};

static inline void UpdateSprites(clTitleDisp2 *hud) {
    if (hud->title >= 0) {
        float off, x, y, s;
        off = Tween_GetValue(hud->slide.get());
        y = sTitlePos.y;
        x = sTitlePos.x - off;
        s = Tween_GetValue(hud->scale.get());
        SpriteHandle_SetScale(hud->sprites[0], s, s);
        SpriteHandle_SetPos(hud->sprites[0], x, y);
        SpriteHandle_SetActiveFlag(hud->sprites[0], 1);
        {
            s *= sCharScale[isEnglishVersion()];
            for (int i = 1; i < hud->count; i++) {
                x = hud->xs[i - 1] - off;
                SpriteHandle_SetScale(hud->sprites[i], s, s);
                SpriteHandle_SetPos(hud->sprites[i], x, sTitlePos.y);
                SpriteHandle_SetActiveFlag(hud->sprites[i], 1);
            }
        }
    }

}

clTitleDisp2::clTitleDisp2(int layer_)
    : layer(layer_), count(0), state(STATE_WAIT), title(-1), titleParam(0), titleName(-1),
      slide(new clFloatCounter(0.0f)), scale(new clFloatCounter(0.0f)) {
    int i;
    Tween_Set(scale.get(), 1, 1.0f, 1.0f);
    title = g_playerData.title;
    titleParam = g_playerData.titleParam;
    titleName = g_playerData.titleName;
    if (title < 0) {
        DebugPrintf("Cancel !!\n");
        return;
    }
    strncpy(name, get_title_name_global(RankLog_Get()), 0x200);
    Tween_Set(slide.get(), 7, 320.0f, 0.0f);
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
        rc.resId = 0xBC7;
        if (g_gameMode == GAMEMODE_VS) {
            int buf = GetDisplayBufferIndex();
            if (buf >= 0 && buf <= 3) {
                rc.resId = buf + 0xBC7;
            }
        }
        sprites[0] = SpriteHandle_CreateDefault(&rc, layer);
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
                ResCtrl_Clear(&rc);
                code = text.glyphs[j];
                if (code == 0xFFFF) {
                    break;
                }
                s = *ps;
                rc.resId = sGlyphTable[code].largeResource;
                rc.scaleX = s;
                rc.scaleY = s;
                xs[j] = x;
                x += *pw;
                sprites[i] = SpriteHandle_CreateDefault(&rc, layer);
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

extern "C" clTitleDisp2 *clTitleDisp2_Create(int layer) {
    return new clTitleDisp2(layer);
}


extern "C" void clTitleDisp2_Load() { PreloadResource(3015); }
extern "C" void clTitleDisp2_Unload() { ReleaseResource(3015); }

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
            Tween_Set(scale.get(), 4, 1.0f, 1.2f);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (scale->Done()) {
            if (1.0f == Tween_GetValue(scale.get())) {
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
    if (id > 0) {
        id--;
        if (id <= 0) {
            id = 0;
            state = STATE_SLIDE_OUT;
            Tween_Set(slide.get(), 7, 0.0f, 320.0f);
        }
    }
    UpdateSprites(this);
    for (int j = 0; j < count; j++) {
        SpriteHandle_RecomputeCull(sprites[j]);
    }
    scale->Step();
    if (scale->Done()) {
        float v = Tween_GetValue(scale.get());
        if (1.2f == v) {
            Tween_Set(scale.get(), 4, 1.2f, 1.0f);
        } else if (1.0f == v) {
            Tween_Set(scale.get(), 1, 1.0f, 1.0f);
        }
    }
}

void clTitleDisp2::Draw() {
}


void clTitleDisp2::SetDelay(int n) {
    if (state < STATE_SLIDE_OUT) {
        id = n + 1;
    }
}
