#include "game/types/sjis_word.h"
#include "game/types/clTitleDisp2.h"

static inline void UpdateSprites(clTitleDisp2 *hud) {
    if (hud->title >= 0) {
        float off, x, y, s;
        off = Tween_GetValue(hud->slide.p);
        y = lbl_806DC140.y;
        x = lbl_806DC140.x - off;
        s = Tween_GetValue(hud->scale.p);
        SpriteHandle_SetScale(hud->sprites[0], s, s);
        SpriteHandle_SetPos(hud->sprites[0], x, y);
        SpriteHandle_SetActiveFlag(hud->sprites[0], 1);
        {
            s *= lbl_806DC148[isJapanese()];
            for (int i = 1; i < hud->count; i++) {
                x = hud->xs[i - 1] - off;
                SpriteHandle_SetScale(hud->sprites[i], s, s);
                SpriteHandle_SetPos(hud->sprites[i], x, lbl_806DC140.y);
                SpriteHandle_SetActiveFlag(hud->sprites[i], 1);
            }
        }
    }

}

clTitleDisp2::clTitleDisp2(int layer_)
    : layer(layer_), count(0), state(-1), title(-1), titleParam(0), titleName(-1),
      slide(new clFloatCounter(lbl_806DC160)), scale(new clFloatCounter(lbl_806DC160)) {
    int i;
    Tween_Set(scale.p, 1, lbl_806DC158, lbl_806DC158);
    title = g_playerData.title;
    titleParam = g_playerData.titleParam;
    titleName = g_playerData.titleName;
    if (title < 0) {
        DebugPrintf("Cancel !!\n");
        return;
    }
    strncpy(name, get_title_name_global(GetRankLog()), 0x200);
    Tween_Set(slide.p, 7, lbl_806DC164, lbl_806DC160);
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
        if (g_gameMode == 2) {
            int buf = GetDisplayBufferIndex();
            if (buf >= 0 && buf <= 3) {
                rc.resId = buf + 0xBC7;
            }
        }
        sprites[0] = SpriteHandle_CreateDefault(&rc, layer);
    }
    {
        ResCtrl rc;
        const float *ps = &lbl_806DC148[isJapanese()];
        const float *pw = &lbl_806DC150[isJapanese()];
        float w = *pw;
        float span = lbl_806DC168 * (float)(count - 1);
        float x = (lbl_806DC140.x - span * w) + lbl_806DC168 * w;
        {
            TextManager text;
            int j;
            TexMgr_SetTexture(&text, name);
            for (i = 1, j = 0; i < count; i++, j++) {
                int code;
                float s;
                ResCtrl_Clear(&rc);
                code = text.glyphs[j];
                if (code == 0xFFFF) {
                    break;
                }
                s = *ps;
                rc.resId = TitleNameHud_nm1_data_804EF1F0[code].resId;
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
    case -1:
        if (g_countdownPhase <= 3) {
            state = 0;
        }
        return;
    case 0:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 1;
        }
        break;
    case 1:
        if (g_countdownPhase <= 2) {
            Tween_Set(scale.p, 4, lbl_806DC158, lbl_806DC15C);
            state = 2;
        }
        break;
    case 2:
        if (scale.p->Done()) {
            if (lbl_806DC158 == Tween_GetValue(scale.p)) {
                state = 3;
            }
        }
        break;
    case 3:
        break;
    case 4:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 5;
            return;
        }
        break;
    case 5:
        return;
    default:
        return;
    }
    if (id > 0) {
        id--;
        if (id <= 0) {
            id = 0;
            state = 4;
            Tween_Set(slide.p, 7, lbl_806DC160, lbl_806DC164);
        }
    }
    UpdateSprites(this);
    for (int j = 0; j < count; j++) {
        SpriteHandle_RecomputeCull(sprites[j]);
    }
    scale.p->Step();
    if (scale.p->Done()) {
        float v = Tween_GetValue(scale.p);
        if (lbl_806DC15C == v) {
            Tween_Set(scale.p, 4, lbl_806DC15C, lbl_806DC158);
        } else if (lbl_806DC158 == v) {
            Tween_Set(scale.p, 1, lbl_806DC158, lbl_806DC158);
        }
    }
}

void clTitleDisp2::Draw() {
}


void clTitleDisp2::SetDelay(int n) {
    if (state < 4) {
        id = n + 1;
    }
}
